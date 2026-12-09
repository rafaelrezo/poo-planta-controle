"""Exportação do histórico em CSV.

ExportadorCsv gera o conteúdo CSV a partir dos registros consultados no
repositório, mantendo os mesmos dados exibidos ao operador. Não consulta o
banco nem escreve na planta.
"""

import csv
import io

from supervisor.modelos import RegistroTelemetria


class ExportadorCsv:
    def exportar(self, registros: list[RegistroTelemetria]) -> str:
        buffer = io.StringIO()
        escritor = csv.writer(buffer)
        escritor.writerow([
            "sessao",
            "ciclo",
            "timestamp",
            "ultimo_comando",
            "bomba",
            "aquecedor",
            "leituras",
            "alarmes",
        ])
        for reg in registros:
            leituras_txt = "; ".join(
                f"{l.tag} ({l.tipo})={l.valor if l.valor is not None else 'null'} {l.unidade} [{l.status}]"
                for l in reg.leituras
            )
            alarmes_txt = "; ".join(
                f"{a.severidade}:{a.codigo}:{a.mensagem}"
                for a in reg.alarmes
            )
            escritor.writerow([
                reg.sessao,
                reg.ciclo,
                reg.timestamp,
                reg.ultimo_comando,
                reg.atuadores.get("bomba", 0.0),
                reg.atuadores.get("aquecedor", 0.0),
                leituras_txt,
                alarmes_txt,
            ])
        return buffer.getvalue()
