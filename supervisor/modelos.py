"""Modelos de dados da telemetria já validada (contrato, seção 4).

LeituraTelemetria: tag, tipo, valor, unidade e status de uma medição.
AlarmeTelemetria: código, mensagem e severidade de um alarme ativo.
RegistroTelemetria: um snapshot completo, identificado por sessão e ciclo,
com leituras, atuadores observados, confirmação do comando e alarmes.
Apenas representam dados; não leem arquivos nem validam regras de negócio.
"""

from dataclasses import dataclass, field


@dataclass(frozen=True)
class LeituraTelemetria:
    tag: str
    tipo: str
    valor: float | None
    unidade: str
    status: str


@dataclass(frozen=True)
class AlarmeTelemetria:
    codigo: str
    mensagem: str
    severidade: str


@dataclass(frozen=True)
class RegistroTelemetria:
    versao: int
    sessao: str
    ciclo: int
    timestamp: str
    leituras: tuple[LeituraTelemetria, ...]
    atuadores: dict[str, float]
    ultimo_comando: int
    erro_comando: str | None = None
    motivo_seguro: str | None = None
    alarmes: tuple[AlarmeTelemetria, ...] = field(default_factory=tuple)
