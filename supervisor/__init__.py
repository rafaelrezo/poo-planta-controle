"""Pacote do supervisório: lê a telemetria do controlador, apresenta ao operador
e registra o histórico. Não recalcula a política de controle nem escreve na planta.
"""

from supervisor.configuracao import ConfiguracaoSupervisor
from supervisor.erros import ErroSupervisor
from supervisor.exportador_csv import ExportadorCsv
from supervisor.leitor_telemetria import LeitorTelemetria
from supervisor.modelos import AlarmeTelemetria, LeituraTelemetria, RegistroTelemetria
from supervisor.repositorio_historico import RepositorioHistorico
from supervisor.repositorio_sqlite import RepositorioHistoricoSqlite
from supervisor.servico_supervisor import ResultadoSupervisao, ServicoSupervisor
from supervisor.validador_telemetria import ValidadorTelemetria

__all__ = [
    "AlarmeTelemetria",
    "ConfiguracaoSupervisor",
    "ErroSupervisor",
    "ExportadorCsv",
    "LeituraTelemetria",
    "LeitorTelemetria",
    "RegistroTelemetria",
    "RepositorioHistorico",
    "RepositorioHistoricoSqlite",
    "ResultadoSupervisao",
    "ServicoSupervisor",
    "ValidadorTelemetria",
]
