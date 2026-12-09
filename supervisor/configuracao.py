"""Parâmetros locais do supervisório.

ConfiguracaoSupervisor reúne o diretório de integração (variável POO_DADOS),
o caminho do banco SQLite, o prazo de obsolescência da aquisição e o intervalo
de atualização da tela. Apenas armazena e fornece esses valores; não lê
arquivos nem aplica regras de apresentação.
"""

from dataclasses import dataclass
import os
from pathlib import Path


@dataclass(frozen=True)
class ConfiguracaoSupervisor:
    diretorio_dados: Path = Path("dados")
    caminho_sqlite: Path = Path("dados/historico_supervisor.sqlite3")
    limite_obsolescencia_seg: float = 10.0
    intervalo_atualizacao_seg: float = 1.0

    @property
    def caminho_telemetria(self) -> Path:
        return self.diretorio_dados / "telemetria.json"

    @classmethod
    def a_partir_do_ambiente(cls) -> "ConfiguracaoSupervisor":
        raw_dados = os.environ.get("POO_DADOS", "dados")
        diretorio = Path(raw_dados)
        raw_db = os.environ.get("POO_SQLITE_DB")
        caminho_db = Path(raw_db) if raw_db else diretorio / "historico_supervisor.sqlite3"
        raw_limite = os.environ.get("POO_LIMITE_OBSOLESCENCIA_SEG", "10.0")
        raw_intervalo = os.environ.get("POO_INTERVALO_ATUALIZACAO_SEG", "1.0")
        try:
            limite = float(raw_limite)
        except ValueError:
            limite = 10.0
        try:
            intervalo = float(raw_intervalo)
        except ValueError:
            intervalo = 1.0
        return cls(
            diretorio_dados=diretorio,
            caminho_sqlite=caminho_db,
            limite_obsolescencia_seg=max(0.1, limite),
            intervalo_atualizacao_seg=max(0.2, intervalo),
        )
