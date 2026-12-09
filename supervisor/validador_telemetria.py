"""Validação da telemetria recebida.

ValidadorTelemetria confere estrutura, tipos, unidades e consistência do JSON
entregue por LeitorTelemetria e, se válido, converte-o em RegistroTelemetria.
Dados inválidos geram ErroSupervisor e nunca viram medições novas. Não lê
arquivos nem decide ações de controle.
"""

import math

from supervisor.erros import ErroSupervisor
from supervisor.modelos import AlarmeTelemetria, LeituraTelemetria, RegistroTelemetria

UNIDADES_POR_TIPO = {
    "nivel": "%",
    "temperatura": "C",
}


def _eh_inteiro_estrito(valor: object) -> bool:
    return isinstance(valor, int) and not isinstance(valor, bool)


def _eh_numero_finito(valor: object) -> bool:
    if isinstance(valor, bool) or not isinstance(valor, (int, float)):
        return False
    return math.isfinite(float(valor))


class ValidadorTelemetria:
    def validar(self, payload: object) -> RegistroTelemetria:
        if not isinstance(payload, dict):
            raise ErroSupervisor("Telemetria deve ser um objeto JSON.")

        versao = payload.get("versao")
        if not _eh_inteiro_estrito(versao) or versao != 1:
            raise ErroSupervisor("Campo 'versao' inválido na telemetria.")

        sessao = payload.get("sessao")
        if not isinstance(sessao, str) or not sessao.strip():
            raise ErroSupervisor("Campo 'sessao' inválido ou vazio na telemetria.")

        ciclo = payload.get("ciclo")
        if not _eh_inteiro_estrito(ciclo) or ciclo < 1:
            raise ErroSupervisor("Campo 'ciclo' deve ser inteiro positivo.")

        timestamp = payload.get("timestamp")
        if not isinstance(timestamp, str) or not timestamp.strip():
            raise ErroSupervisor("Campo 'timestamp' inválido ou vazio na telemetria.")

        leituras_raw = payload.get("leituras")
        if not isinstance(leituras_raw, list):
            raise ErroSupervisor("Campo 'leituras' deve ser uma lista.")

        leituras_validadas: list[LeituraTelemetria] = []
        for item in leituras_raw:
            if not isinstance(item, dict):
                raise ErroSupervisor("Cada leitura deve ser um objeto JSON.")
            tag = item.get("tag")
            tipo = item.get("tipo")
            unidade = item.get("unidade")
            status = item.get("status")
            valor_raw = item.get("valor")

            if not isinstance(tag, str) or not tag.strip():
                raise ErroSupervisor("Leitura com 'tag' inválida.")
            if not isinstance(tipo, str) or not tipo.strip():
                raise ErroSupervisor("Leitura com 'tipo' inválido.")
            if not isinstance(unidade, str) or not unidade.strip():
                raise ErroSupervisor("Leitura com 'unidade' inválida.")
            if not isinstance(status, str) or not status.strip():
                raise ErroSupervisor("Leitura com 'status' inválido.")

            unidade_esperada = UNIDADES_POR_TIPO.get(tipo)
            if unidade_esperada is not None and unidade != unidade_esperada:
                raise ErroSupervisor(
                    f"Unidade '{unidade}' incompatível com tipo '{tipo}' (esperado '{unidade_esperada}')."
                )

            if status == "operando":
                if not _eh_numero_finito(valor_raw):
                    raise ErroSupervisor(f"Leitura '{tag}' em 'operando' exige valor numérico finito.")
                valor_final: float | None = float(valor_raw)
            else:
                if valor_raw is None:
                    valor_final = None
                elif _eh_numero_finito(valor_raw):
                    valor_final = float(valor_raw)
                else:
                    raise ErroSupervisor(f"Leitura '{tag}' contém valor inválido.")

            leituras_validadas.append(
                LeituraTelemetria(
                    tag=tag,
                    tipo=tipo,
                    valor=valor_final,
                    unidade=unidade,
                    status=status,
                )
            )

        atuadores_raw = payload.get("atuadores")
        if not isinstance(atuadores_raw, dict):
            raise ErroSupervisor("Campo 'atuadores' deve ser um objeto JSON.")
        atuadores_validados: dict[str, float] = {}
        for chave_atuador in ("bomba", "aquecedor"):
            if chave_atuador not in atuadores_raw:
                raise ErroSupervisor(f"Atuador obrigatório '{chave_atuador}' ausente.")
            val_atuador = atuadores_raw[chave_atuador]
            if not _eh_numero_finito(val_atuador):
                raise ErroSupervisor(f"Valor de atuador '{chave_atuador}' inválido.")
            atuadores_validados[chave_atuador] = float(val_atuador)

        ultimo_comando = payload.get("ultimo_comando", 0)
        if not _eh_inteiro_estrito(ultimo_comando) or ultimo_comando < 0:
            raise ErroSupervisor("Campo 'ultimo_comando' inválido.")

        erro_comando_raw = payload.get("erro_comando")
        if erro_comando_raw is not None and not isinstance(erro_comando_raw, str):
            raise ErroSupervisor("Campo 'erro_comando' deve ser string ou null.")

        motivo_seguro_raw = payload.get("motivo_seguro")
        if motivo_seguro_raw is not None and not isinstance(motivo_seguro_raw, str):
            raise ErroSupervisor("Campo 'motivo_seguro' deve ser string ou null.")

        alarmes_raw = payload.get("alarmes", [])
        if not isinstance(alarmes_raw, list):
            raise ErroSupervisor("Campo 'alarmes' deve ser uma lista.")

        alarmes_validados: list[AlarmeTelemetria] = []
        for alarme in alarmes_raw:
            if not isinstance(alarme, dict):
                raise ErroSupervisor("Cada alarme deve ser um objeto JSON.")
            codigo = alarme.get("codigo")
            mensagem = alarme.get("mensagem")
            severidade = alarme.get("severidade")
            if not all(isinstance(x, str) and x.strip() for x in (codigo, mensagem, severidade)):
                raise ErroSupervisor("Alarme com campos obrigatórios inválidos.")
            alarmes_validados.append(
                AlarmeTelemetria(
                    codigo=codigo,
                    mensagem=mensagem,
                    severidade=severidade,
                )
            )

        return RegistroTelemetria(
            versao=versao,
            sessao=sessao,
            ciclo=ciclo,
            timestamp=timestamp,
            leituras=tuple(leituras_validadas),
            atuadores=atuadores_validados,
            ultimo_comando=ultimo_comando,
            erro_comando=erro_comando_raw,
            motivo_seguro=motivo_seguro_raw,
            alarmes=tuple(alarmes_validados),
        )
