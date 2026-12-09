# Registro de uso de IA da equipe

O código inicial fornecido pelo docente é identificado pelo primeiro commit.
Registre abaixo o uso de IA nas alterações da equipe; se não houve, registre isso.

| Data e ferramenta | Pedido | Aceito | Rejeitado | Justificativa técnica e validação |
|---|---|---|---|---|
| 2026-12-08 — Gemini | Refatoração do controlador em C++ (`class` em vez de `struct`, separação em `include/` e `src/`, `main.cpp` enxuto) e atualização do `AI_LOG.md`. | Arquitetura orientada a objetos em C++17, escrita atômica e testes autorais. | Concentrar toda a lógica no `main.cpp` ou usar `struct`s locais. | Compilado com `-std=c++17 -Wall -Wextra -Werror -pedantic` e validado com suíte de testes. |
| 2026-12-08 — Gemini | Completar os módulos do supervisório em Python (`__init__.py`, `configuracao.py`, `erros.py`, `modelos.py`, `leitor_telemetria.py`, `validador_telemetria.py`, `repositorio_sqlite.py`, `exportador_csv.py`, `servico_supervisor.py`, `interface/componentes.py` e `app.py` enxuto) e verificar/configurar o SQLite. | Separação de responsabilidades em camadas com `ServicoSupervisor`, `RepositorioHistoricoSqlite` com `UNIQUE(sessao, ciclo)`, exportação CSV e testes autorais. | Misturar acesso a arquivos, SQLite ou regras de validação diretamente em `app.py`. | Validado com `tools/testar.py --etapa 03` (testes de planta, controlador, `AppTest` do Streamlit e testes autorais). |
