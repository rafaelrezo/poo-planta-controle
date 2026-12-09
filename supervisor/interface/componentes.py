"""Componentes visuais do supervisório.

Funções de apresentação: tabela de leituras com unidades, gráficos das duas
grandezas, atuação observada e confirmação do comando, alarmes, idade da
aquisição e botão de exportação CSV. Apenas exibem o resultado recebido de
ServicoSupervisor; não leem arquivos, não acessam o banco e não decidem controle.
"""

import pandas as pd
import streamlit as st

from supervisor.exportador_csv import ExportadorCsv
from supervisor.modelos import RegistroTelemetria
from supervisor.servico_supervisor import ResultadoSupervisao


def _montar_tabela_leituras(registro: RegistroTelemetria) -> pd.DataFrame:
    linhas = [
        {
            "tag": item.tag,
            "tipo": item.tipo,
            "valor": item.valor,
            "unidade": item.unidade,
            "status": item.status,
        }
        for item in registro.leituras
    ]
    return pd.DataFrame(linhas)


def _montar_serie_grandeza(historico: list[RegistroTelemetria], tipo_grandeza: str) -> pd.DataFrame:
    pontos = []
    for reg in historico:
        for leitura in reg.leituras:
            if leitura.tipo == tipo_grandeza and leitura.valor is not None and leitura.status == "operando":
                pontos.append({"ciclo": reg.ciclo, tipo_grandeza: leitura.valor})
    if not pontos:
        return pd.DataFrame()
    return pd.DataFrame(pontos).set_index("ciclo")


def renderizar_estado_supervisao(resultado: ResultadoSupervisao, exportador: ExportadorCsv | None = None) -> None:
    if not resultado.ok or resultado.registro is None:
        st.error(resultado.mensagem_erro or "Telemetria indisponível ou inválida.")
        return

    registro = resultado.registro
    idade_txt = (
        f"{resultado.idade_segundos:.1f}s ({resultado.estado_idade})"
        if resultado.idade_segundos is not None
        else f"desconhecida ({resultado.estado_idade})"
    )

    c1, c2, c3, c4 = st.columns(4)
    c1.metric("Sessão", registro.sessao)
    c2.metric("Ciclo", str(registro.ciclo))
    c3.metric("Último comando", str(registro.ultimo_comando))
    c4.metric("Idade da aquisição", idade_txt)

    if resultado.estado_idade == "obsoleta":
        st.warning("Aquisição obsoleta: o snapshot atual ultrapassou o limite de frescor configurado.")

    if registro.erro_comando:
        st.warning(f"Diagnóstico de comando: {registro.erro_comando}")

    if registro.motivo_seguro:
        st.info(f"Estado seguro da planta: {registro.motivo_seguro}")

    st.subheader("Leituras da planta")
    df_leituras = _montar_tabela_leituras(registro)
    if not df_leituras.empty:
        st.dataframe(df_leituras, width="stretch", hide_index=True)
    else:
        st.warning("Nenhuma leitura presente na telemetria.")

    historico = resultado.historico or [registro]
    df_nivel = _montar_serie_grandeza(historico, "nivel")
    df_temp = _montar_serie_grandeza(historico, "temperatura")
    if not df_nivel.empty or not df_temp.empty:
        st.subheader("Histórico das grandezas por ciclo")
        col_g1, col_g2 = st.columns(2)
        with col_g1:
            if not df_nivel.empty:
                st.caption("Nível (%)")
                st.line_chart(df_nivel)
        with col_g2:
            if not df_temp.empty:
                st.caption("Temperatura (C)")
                st.line_chart(df_temp)

    st.subheader("Atuação observada e confirmação")
    st.json({
        "atuadores": registro.atuadores,
        "ultimo_comando": registro.ultimo_comando,
        "timestamp_aquisicao": registro.timestamp,
    })

    st.subheader("Alarmes")
    if registro.alarmes:
        for alarme in registro.alarmes:
            texto = f"[{alarme.codigo}] {alarme.mensagem}"
            if alarme.severidade.lower() == "critico":
                st.error(texto)
            else:
                st.warning(texto)
    else:
        st.success("Sem alarmes ativos.")

    exp = exportador or ExportadorCsv()
    csv_conteudo = exp.exportar(historico)
    st.download_button(
        label="Exportar histórico (CSV)",
        data=csv_conteudo,
        file_name=f"historico_{registro.sessao}.csv",
        mime="text/csv",
    )
