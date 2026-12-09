"""Ponto de partida da interface; o controlador é responsável pelas decisões."""

import sys
import time
from pathlib import Path

import streamlit as st

# Permite `from supervisor...` sob `streamlit run supervisor/app.py` e AppTest.
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from supervisor.configuracao import ConfiguracaoSupervisor
from supervisor.interface.componentes import renderizar_estado_supervisao
from supervisor.servico_supervisor import ServicoSupervisor


def main() -> None:
    config = ConfiguracaoSupervisor.a_partir_do_ambiente()
    servico = ServicoSupervisor(config)

    st.title("Supervisório da planta didática")
    st.caption(
        f"Diretório de integração: {config.diretorio_dados} | "
        f"Fonte: {config.caminho_telemetria.name} | SQLite: {config.caminho_sqlite}"
    )

    col_a, col_b, col_c = st.columns([1, 1, 2])
    with col_a:
        if st.button("Atualizar agora"):
            st.rerun()
    with col_b:
        ao_vivo = st.toggle("Ao vivo", value=False)
    with col_c:
        intervalo = st.slider(
            "Intervalo (s)",
            min_value=0.5,
            max_value=5.0,
            value=float(config.intervalo_atualizacao_seg),
            step=0.5,
        )

    resultado = servico.atualizar()
    renderizar_estado_supervisao(resultado)

    if ao_vivo:
        time.sleep(intervalo)
        st.rerun()


if __name__ == "__main__":
    main()
