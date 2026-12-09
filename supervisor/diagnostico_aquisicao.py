"""Diagnóstico da aquisição apresentada."""

from datetime import datetime, timezone


def parse_iso_utc(timestamp_str: str):
    if not isinstance(timestamp_str, str) or not timestamp_str:
        return None
    try:
        if timestamp_str.endswith("Z"):
            return datetime.fromisoformat(timestamp_str[:-1] + "+00:00")
        return datetime.fromisoformat(timestamp_str)
    except ValueError:
        return None


def classificar_idade(timestamp_str: str, limite_segundos: float = 10.0, agora=None):
    dt = parse_iso_utc(timestamp_str)
    if dt is None:
        return "invalida", None
    if dt.tzinfo is None:
        dt = dt.replace(tzinfo=timezone.utc)
    ref = agora or datetime.now(timezone.utc)
    idade = max(0.0, (ref - dt).total_seconds())
    estado = "obsoleta" if idade > limite_segundos else "ok"
    return estado, idade
