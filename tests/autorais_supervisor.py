from datetime import datetime, timezone
from pathlib import Path
import tempfile
import unittest

from supervisor.configuracao import ConfiguracaoSupervisor
from supervisor.diagnostico_aquisicao import classificar_idade, parse_iso_utc
from supervisor.erros import ErroSupervisor
from supervisor.exportador_csv import ExportadorCsv
from supervisor.modelos import AlarmeTelemetria, LeituraTelemetria, RegistroTelemetria
from supervisor.repositorio_sqlite import RepositorioHistoricoSqlite
from supervisor.servico_supervisor import ServicoSupervisor
from supervisor.validador_telemetria import ValidadorTelemetria


class TestAutoraisSupervisor(unittest.TestCase):
    def test_parse_iso_utc_valido_e_invalido(self):
        dt = parse_iso_utc("2026-10-21T18:00:00Z")
        self.assertIsNotNone(dt)
        self.assertEqual(dt.year, 2026)
        self.assertIsNone(parse_iso_utc("invalido"))
        self.assertIsNone(parse_iso_utc(""))

    def test_classificar_idade_ok_e_obsoleta(self):
        agora = datetime(2026, 10, 21, 18, 0, 20, tzinfo=timezone.utc)
        estado_ok, idade_ok = classificar_idade("2026-10-21T18:00:15Z", limite_segundos=10.0, agora=agora)
        self.assertEqual(estado_ok, "ok")
        self.assertEqual(idade_ok, 5.0)

        estado_obs, idade_obs = classificar_idade("2026-10-21T18:00:00Z", limite_segundos=10.0, agora=agora)
        self.assertEqual(estado_obs, "obsoleta")
        self.assertEqual(idade_obs, 20.0)

    def test_sqlite_deduplica_por_sessao_e_ciclo_e_exporta_csv(self):
        with tempfile.TemporaryDirectory() as tmp:
            db_path = Path(tmp) / "historico.sqlite3"
            repo = RepositorioHistoricoSqlite(db_path)

            reg1 = RegistroTelemetria(
                versao=1,
                sessao="sess-1",
                ciclo=1,
                timestamp="2026-10-21T18:00:00Z",
                leituras=(
                    LeituraTelemetria("LT-01", "nivel", 42.5, "%", "operando"),
                    LeituraTelemetria("TT-01", "temperatura", 25.0, "C", "operando"),
                ),
                atuadores={"bomba": 10.0, "aquecedor": 25.0},
                ultimo_comando=1,
                alarmes=(AlarmeTelemetria("NIVEL_BAIXO", "Nivel abaixo da faixa", "aviso"),),
            )
            self.assertTrue(repo.registrar(reg1))
            self.assertFalse(repo.registrar(reg1))
            self.assertEqual(len(repo.consultar_historico("sess-1")), 1)
            self.assertEqual(repo.listar_sessoes(), ["sess-1"])

            csv_out = ExportadorCsv().exportar(repo.consultar_historico("sess-1"))
            self.assertIn("sess-1", csv_out)
            self.assertIn("42.5", csv_out)

    def test_validador_rejeita_unidade_incompativel(self):
        validador = ValidadorTelemetria()
        payload = {
            "versao": 1,
            "sessao": "sess-1",
            "ciclo": 1,
            "timestamp": "2026-10-21T18:00:00Z",
            "leituras": [{"tag": "LT-01", "tipo": "nivel", "valor": 50.0, "unidade": "C", "status": "operando"}],
            "atuadores": {"bomba": 0.0, "aquecedor": 0.0},
            "ultimo_comando": 0,
            "alarmes": [],
        }
        with self.assertRaises(ErroSupervisor):
            validador.validar(payload)

    def test_servico_supervisor_registra_telemetria_valida(self):
        with tempfile.TemporaryDirectory() as tmp:
            dados = Path(tmp)
            tel_file = dados / "telemetria.json"
            tel_file.write_text(
                '{"versao":1,"sessao":"s-ok","ciclo":3,"timestamp":"2026-12-08T22:50:00Z",'
                '"leituras":[{"tag":"LT-01","tipo":"nivel","valor":55.0,"unidade":"%","status":"operando"}],'
                '"atuadores":{"bomba":0.0,"aquecedor":0.0},"ultimo_comando":2,"alarmes":[]}',
                encoding="utf-8",
            )
            cfg = ConfiguracaoSupervisor(diretorio_dados=dados, caminho_sqlite=dados / "sup.db")
            srv = ServicoSupervisor(cfg)
            res = srv.atualizar()
            self.assertTrue(res.ok)
            self.assertTrue(res.novo_registro_salvo)
            self.assertEqual(res.registro.ciclo, 3)


if __name__ == "__main__":
    unittest.main()
