"""Implementação SQLite do repositório de histórico.

RepositorioHistoricoSqlite cumpre RepositorioHistorico com restrição de
unicidade em (sessão, ciclo), de modo que atualizar a tela ou reler o mesmo
snapshot não duplique registros. Não deduplica por timestamp, pois vários
ciclos podem compartilhar o mesmo segundo. Não apresenta nem exporta dados.
"""

import json
from pathlib import Path
import sqlite3

from supervisor.erros import ErroSupervisor
from supervisor.modelos import AlarmeTelemetria, LeituraTelemetria, RegistroTelemetria
from supervisor.repositorio_historico import RepositorioHistorico


class RepositorioHistoricoSqlite(RepositorioHistorico):
    def __init__(self, caminho_db: Path | str) -> None:
        self._caminho_db = str(caminho_db)
        if self._caminho_db != ":memory:":
            Path(self._caminho_db).parent.mkdir(parents=True, exist_ok=True)
        self._conexao_compartilhada: sqlite3.Connection | None = None
        if self._caminho_db == ":memory:":
            self._conexao_compartilhada = sqlite3.connect(":memory:")
        self._inicializar_schema()

    def _conectar(self) -> sqlite3.Connection:
        if self._conexao_compartilhada is not None:
            return self._conexao_compartilhada
        return sqlite3.connect(self._caminho_db, timeout=10.0)

    def _fechar_se_necessario(self, conn: sqlite3.Connection) -> None:
        if conn is not self._conexao_compartilhada:
            conn.close()

    def _inicializar_schema(self) -> None:
        conn = self._conectar()
        try:
            with conn:
                conn.execute(
                    """
                    CREATE TABLE IF NOT EXISTS historico_telemetria (
                        id INTEGER PRIMARY KEY AUTOINCREMENT,
                        versao INTEGER NOT NULL,
                        sessao TEXT NOT NULL,
                        ciclo INTEGER NOT NULL,
                        timestamp TEXT NOT NULL,
                        leituras_json TEXT NOT NULL,
                        atuadores_json TEXT NOT NULL,
                        ultimo_comando INTEGER NOT NULL,
                        erro_comando TEXT,
                        motivo_seguro TEXT,
                        alarmes_json TEXT NOT NULL,
                        UNIQUE(sessao, ciclo)
                    )
                    """
                )
                conn.execute(
                    """
                    CREATE INDEX IF NOT EXISTS idx_historico_sessao_ciclo
                    ON historico_telemetria (sessao, ciclo)
                    """
                )
        except sqlite3.Error as exc:
            raise ErroSupervisor(f"Falha ao inicializar banco SQLite: {exc}") from exc
        finally:
            self._fechar_se_necessario(conn)

    def registrar(self, registro: RegistroTelemetria) -> bool:
        leituras_payload = [
            {
                "tag": item.tag,
                "tipo": item.tipo,
                "valor": item.valor,
                "unidade": item.unidade,
                "status": item.status,
            }
            for item in registro.leituras
        ]
        alarmes_payload = [
            {
                "codigo": item.codigo,
                "mensagem": item.mensagem,
                "severidade": item.severidade,
            }
            for item in registro.alarmes
        ]

        conn = self._conectar()
        try:
            with conn:
                cursor = conn.execute(
                    """
                    INSERT OR IGNORE INTO historico_telemetria (
                        versao, sessao, ciclo, timestamp,
                        leituras_json, atuadores_json, ultimo_comando,
                        erro_comando, motivo_seguro, alarmes_json
                    ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                    """,
                    (
                        registro.versao,
                        registro.sessao,
                        registro.ciclo,
                        registro.timestamp,
                        json.dumps(leituras_payload, ensure_ascii=False),
                        json.dumps(registro.atuadores, ensure_ascii=False),
                        registro.ultimo_comando,
                        registro.erro_comando,
                        registro.motivo_seguro,
                        json.dumps(alarmes_payload, ensure_ascii=False),
                    ),
                )
                return cursor.rowcount > 0
        except sqlite3.Error as exc:
            raise ErroSupervisor(f"Falha ao gravar no SQLite: {exc}") from exc
        finally:
            self._fechar_se_necessario(conn)

    def consultar_historico(self, sessao: str | None = None, limite: int = 200) -> list[RegistroTelemetria]:
        limite_seguro = max(1, int(limite))
        conn = self._conectar()
        try:
            if sessao:
                linhas = conn.execute(
                    """
                    SELECT versao, sessao, ciclo, timestamp,
                           leituras_json, atuadores_json, ultimo_comando,
                           erro_comando, motivo_seguro, alarmes_json
                    FROM historico_telemetria
                    WHERE sessao = ?
                    ORDER BY ciclo ASC
                    LIMIT ?
                    """,
                    (sessao, limite_seguro),
                ).fetchall()
            else:
                linhas = conn.execute(
                    """
                    SELECT versao, sessao, ciclo, timestamp,
                           leituras_json, atuadores_json, ultimo_comando,
                           erro_comando, motivo_seguro, alarmes_json
                    FROM historico_telemetria
                    ORDER BY id ASC
                    LIMIT ?
                    """,
                    (limite_seguro,),
                ).fetchall()
            return [self._linha_para_registro(linha) for linha in linhas]
        except sqlite3.Error as exc:
            raise ErroSupervisor(f"Falha ao consultar histórico SQLite: {exc}") from exc
        finally:
            self._fechar_se_necessario(conn)

    def listar_sessoes(self) -> list[str]:
        conn = self._conectar()
        try:
            linhas = conn.execute(
                """
                SELECT sessao, MIN(id) AS primeira_ordem
                FROM historico_telemetria
                GROUP BY sessao
                ORDER BY primeira_ordem ASC
                """
            ).fetchall()
            return [str(linha[0]) for linha in linhas]
        except sqlite3.Error as exc:
            raise ErroSupervisor(f"Falha ao listar sessões no SQLite: {exc}") from exc
        finally:
            self._fechar_se_necessario(conn)

    @staticmethod
    def _linha_para_registro(linha: tuple) -> RegistroTelemetria:
        (
            versao,
            sessao,
            ciclo,
            timestamp,
            leituras_json,
            atuadores_json,
            ultimo_comando,
            erro_comando,
            motivo_seguro,
            alarmes_json,
        ) = linha

        leituras_lista = json.loads(leituras_json)
        alarmes_lista = json.loads(alarmes_json)
        atuadores_dict = json.loads(atuadores_json)

        leituras = tuple(
            LeituraTelemetria(
                tag=str(item["tag"]),
                tipo=str(item["tipo"]),
                valor=item["valor"],
                unidade=str(item["unidade"]),
                status=str(item["status"]),
            )
            for item in leituras_lista
        )
        alarmes = tuple(
            AlarmeTelemetria(
                codigo=str(item["codigo"]),
                mensagem=str(item["mensagem"]),
                severidade=str(item["severidade"]),
            )
            for item in alarmes_lista
        )
        atuadores = {str(k): float(v) for k, v in atuadores_dict.items()}

        return RegistroTelemetria(
            versao=int(versao),
            sessao=str(sessao),
            ciclo=int(ciclo),
            timestamp=str(timestamp),
            leituras=leituras,
            atuadores=atuadores,
            ultimo_comando=int(ultimo_comando),
            erro_comando=erro_comando,
            motivo_seguro=motivo_seguro,
            alarmes=alarmes,
        )
