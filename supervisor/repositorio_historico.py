"""Interface do repositório de histórico (padrão Repository).

RepositorioHistorico define o contrato de persistência: registrar um
RegistroTelemetria sem duplicar a identidade (sessão, ciclo), consultar
registros e listar sessões. Isola a persistência da tela e permite testar o
histórico sem Streamlit. Não implementa armazenamento específico.
"""

from abc import ABC, abstractmethod

from supervisor.modelos import RegistroTelemetria


class RepositorioHistorico(ABC):
    @abstractmethod
    def registrar(self, registro: RegistroTelemetria) -> bool:
        """Registra o snapshot se (sessao, ciclo) ainda não existir. Retorna True se inserido."""

    @abstractmethod
    def consultar_historico(self, sessao: str | None = None, limite: int = 200) -> list[RegistroTelemetria]:
        """Retorna registros ordenados por ciclo."""

    @abstractmethod
    def listar_sessoes(self) -> list[str]:
        """Lista sessões distintas registradas."""
