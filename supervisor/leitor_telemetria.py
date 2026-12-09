"""Leitura de telemetria.json.

LeitorTelemetria lê o arquivo produzido pelo controlador e entrega o conteúdo
JSON interpretado, sem converter campos para os modelos. Sinaliza arquivo
ausente ou JSON inválido por meio de ErroSupervisor. Não valida o conteúdo
(ValidadorTelemetria) e consome apenas telemetria.json, nunca planta.json.
"""

import json
from pathlib import Path

from supervisor.erros import ErroSupervisor


class LeitorTelemetria:
    def __init__(self, caminho_arquivo: Path) -> None:
        self._caminho = Path(caminho_arquivo)

    @property
    def caminho(self) -> Path:
        return self._caminho

    def ler(self) -> object:
        if not self._caminho.exists():
            raise ErroSupervisor(
                f"Telemetria ausente em {self._caminho}. Aguardando publicação do controlador."
            )
        try:
            conteudo = self._caminho.read_text(encoding="utf-8")
            return json.loads(conteudo)
        except OSError as exc:
            raise ErroSupervisor(f"Falha ao ler telemetria em {self._caminho}: {exc}") from exc
        except json.JSONDecodeError as exc:
            raise ErroSupervisor(f"JSON inválido em {self._caminho}: {exc}") from exc
