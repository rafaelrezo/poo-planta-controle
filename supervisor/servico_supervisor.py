"""Coordenação do supervisório.

ServicoSupervisor encadeia leitura (LeitorTelemetria), validação
(ValidadorTelemetria), diagnóstico (DiagnosticoAquisicao) e registro no
RepositorioHistorico, devolvendo à tela um resultado pronto para apresentar.
Mantém app.py fino e testável sem Streamlit. Não desenha a interface e não
recalcula a política de controle.
"""

from dataclasses import dataclass

from supervisor.configuracao import ConfiguracaoSupervisor
from supervisor.diagnostico_aquisicao import classificar_idade
from supervisor.erros import ErroSupervisor
from supervisor.leitor_telemetria import LeitorTelemetria
from supervisor.modelos import RegistroTelemetria
from supervisor.repositorio_historico import RepositorioHistorico
from supervisor.repositorio_sqlite import RepositorioHistoricoSqlite
from supervisor.validador_telemetria import ValidadorTelemetria


@dataclass(frozen=True)
class ResultadoSupervisao:
    ok: bool
    mensagem_erro: str | None = None
    registro: RegistroTelemetria | None = None
    estado_idade: str = "desconhecida"
    idade_segundos: float | None = None
    novo_registro_salvo: bool = False
    historico: list[RegistroTelemetria] | None = None
    sessoes: list[str] | None = None


class ServicoSupervisor:
    def __init__(
        self,
        configuracao: ConfiguracaoSupervisor,
        leitor: LeitorTelemetria | None = None,
        validador: ValidadorTelemetria | None = None,
        repositorio: RepositorioHistorico | None = None,
    ) -> None:
        self._config = configuracao
        self._leitor = leitor or LeitorTelemetria(configuracao.caminho_telemetria)
        self._validador = validador or ValidadorTelemetria()
        self._repositorio = repositorio or RepositorioHistoricoSqlite(configuracao.caminho_sqlite)

    @property
    def repositorio(self) -> RepositorioHistorico:
        return self._repositorio

    def atualizar(self, sessao_filtro: str | None = None) -> ResultadoSupervisao:
        try:
            payload = self._leitor.ler()
            registro = self._validador.validar(payload)
            novo_salvo = self._repositorio.registrar(registro)
            estado_idade, idade_seg = classificar_idade(
                registro.timestamp,
                limite_segundos=self._config.limite_obsolescencia_seg,
            )
            sessoes = self._repositorio.listar_sessoes()
            sessao_consulta = sessao_filtro or registro.sessao
            historico = self._repositorio.consultar_historico(sessao=sessao_consulta)
            return ResultadoSupervisao(
                ok=True,
                registro=registro,
                estado_idade=estado_idade,
                idade_segundos=idade_seg,
                novo_registro_salvo=novo_salvo,
                historico=historico,
                sessoes=sessoes,
            )
        except ErroSupervisor as exc:
            sessoes = self._repositorio.listar_sessoes()
            historico = self._repositorio.consultar_historico(sessao=sessao_filtro)
            return ResultadoSupervisao(
                ok=False,
                mensagem_erro=str(exc),
                historico=historico,
                sessoes=sessoes,
            )
