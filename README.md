# Planta, Controlador e Supervisório (`poo-planta-controle`)

Projeto final da disciplina de **Programação Orientada a Objetos (2026/2)** integrando três processos independentes executados localmente com troca de snapshots via arquivos JSON UTF-8:

```text
Planta (Python) --planta.json--> Controlador (C++17) --telemetria.json--> Supervisório (Streamlit)
       ^                                  |
       +--------comando_planta.json-------+
```

- **Planta simulada (`planta/simulador.py`):** simula o estado físico didático de um tanque com nível e temperatura, aplica perturbações pseudoaleatórias, recebe comandos de atuação e publica `dados/planta.json`.
- **Controlador (`controlador/` em C++17):** lê e valida `dados/planta.json`, avalia alarmes, executa a estratégia de controle selecionada, publica `dados/comando_planta.json` e `dados/telemetria.json`, e mantém o estado do controlador em `dados/controlador_estado.json`.
- **Supervisório (`supervisor/` em Python + Streamlit):** lê e valida exclusivamente `dados/telemetria.json`, diagnostica a idade da aquisição, exibe leituras, gráficos, atuação observada e alarmes, registra o histórico deduplicado em SQLite e exporta relatórios em CSV.

---

## 1. Cenário, grandezas, atuadores e limites

- **Cenário:** controle de nível e temperatura em um tanque didático alimentado por uma bomba de enchimento e um aquecedor.
- **Grandezas adquiridas:**
  - `LT-01` (`nivel`): unidade `%`, faixa didática `[0.0, 100.0]`.
  - `TT-01` (`temperatura`): unidade `C`, faixa didática `[0.0, 100.0]`.
- **Atuadores:**
  - `bomba`: percentual de atuação em `[0.0, 100.0]`.
  - `aquecedor`: percentual de atuação em `[0.0, 100.0]`.
- **Limites do modelo e da comunicação:**
  - A dinâmica da planta é didática (sem calibração física), com variações por ciclo, perturbações pseudoaleatórias e saturação em `[0.0, 100.0]`.
  - Cada aquisição é identificada pelo par `(sessao, ciclo)`; reiniciar a planta gera nova `sessao` e invalida comandos da sessão anterior.
  - Como os arquivos JSON armazenam o snapshot mais recente, um consumidor mais lento pode perder ciclos intermediários (o histórico persiste os ciclos observados sem prometer aquisição sem perdas).

---

## 2. Dependências e configuração do ambiente

- **Compilador e ferramentas C++:** `g++` com C++17 (`-std=c++17 -Wall -Wextra -Werror -pedantic`), GNU `make` e ferramentas de cobertura (`gcov` / `gcovr` / `lcov`).
- **Python e ambiente virtual:** Python 3.10+ (recomendado 3.12+) com `venv` e `pip`.

```bash
python3 -m venv .venv
.venv/bin/python -m pip install --upgrade pip
.venv/bin/python -m pip install -r requirements.txt -r requirements-dev.txt
```

> **Ambiente WSL:** Execute os comandos dentro do WSL para manter compatibilidade com o Makefile e a CI. Se houver aviso de *clock skew* no `make` após suspensão do Windows, ajuste o relógio do WSL (`sudo hwclock -s`) ou reinicie o WSL (`wsl --shutdown` no PowerShell).

---

## 3. Compilação, testes e cobertura

Compilar o controlador e os testes autorais C++:

```bash
make build
```

Executar a suíte de testes (`ETAPA_ATUAL=03`):

```bash
make test ETAPA=03 PYTHON=.venv/bin/python
```

Gerar relatórios de cobertura C++ e Python:

```bash
make cobertura ETAPA=03 PYTHON=.venv/bin/python
```

Relatórios gerados:
- `build/relatorios/cpp/index.html` (linhas e ramificações do controlador C++)
- `build/relatorios/python/index.html` (linhas e ramificações do código Python)
- `build/relatorios/LEIA-ME.md` (resumo da execução)

---

## 4. Execução dos três processos

Execute os três processos em terminais separados na raiz do repositório:

1. **Planta:**
   ```bash
   make planta PYTHON=.venv/bin/python
   ```
2. **Controlador C++ (em loop contínuo):**
   ```bash
   make build && ./build/controlador --dados dados
   ```
   *(Para executar um único ciclo: `./build/controlador --dados dados --uma-vez`; para escolher política: `--modo proporcional` ou `--modo liga-desliga`.)*
3. **Supervisório Streamlit:**
   ```bash
   make supervisor PYTHON=.venv/bin/python
   ```

---

## 5. Parâmetros, alarmes, expiração e obsolescência

- **Parâmetros padrão do controlador (`ConfiguracaoControle`):** `setpointNivel = 50.0` (`%`), `kpNivel = 2.0`, `setpointTemperatura = 30.0` (`C`), `kpTemperatura = 5.0`. A política `ControleLigaDesliga` utiliza bandas de histerese e potência acionada configuradas.
- **Alarmes (`AnalisadorAlarmes`):**
  - `FALHA_LEITURA` (`critico`): leitura fora de `operando` ou valor numérico inválido.
  - `NIVEL_BAIXO` (`aviso`): nível abaixo de `15.0` (`%`).
  - `NIVEL_ALTO` (`aviso`): nível acima de `85.0` (`%`).
  - `TEMP_BAIXA` (`aviso`): temperatura abaixo de `10.0` (`C`).
  - `TEMP_ALTA` (`critico`): temperatura acima de `60.0` (`C`).
- **Expiração de comando vs. obsolescência de aquisição:**
  - Na planta, comandos sem renovação válida expiram após `5` ciclos por padrão (`--timeout-comando`), zerando os atuadores em estado seguro.
  - No supervisório, o prazo de obsolescência da aquisição é `10.0s` por padrão (configurável via `POO_LIMITE_OBSOLESCENCIA_SEG`). Quando ultrapassado, a tela sinaliza aquisição obsoleta.
- **Recuperação de falhas:** falhas de arquivo ausente ou JSON inválido não sobrescrevem snapshots válidos anteriores com dados inventados; ao restaurar a escrita válida de `planta.json` e `telemetria.json`, o fluxo retorna ao normal.

---

## 6. Contrato de arquivos e escrita atômica

| Arquivo em `dados/` | Único escritor | Leitor | Significado |
|---|---|---|---|
| `planta.json` | Planta | Controlador | Última aquisição e confirmação de `ultimo_comando` |
| `comando_planta.json` | Controlador | Planta | Próxima atuação solicitada (`versao`, `sessao`, `id`, `atuadores`) |
| `telemetria.json` | Controlador | Supervisório | Aquisição validada, confirmação, estados e `alarmes` |
| `controlador_estado.json` | Controlador | Controlador | Último `(sessao, ciclo)` processado e último `id` emitido |

Cada escritor grava primeiro em um arquivo temporário no mesmo diretório e substitui o destino por renomeação atômica. O supervisório não escreve na entrada da planta nem recalcula a política de controle.

---

## 7. Arquitetura, UML e padrões de projeto

### Diagrama de classes (UML)

```mermaid
classDiagram
    direction LR

    class ControladorProcesso {
        -ConfiguracaoControle config_
        -PoliticaControle& politica_
        +executarCicloUnico(diretorioDados) int
    }

    class PoliticaControle {
        <<interface>>
        +calcularAtuacao(nivelAtual, temperaturaAtual, setpointNivel, setpointTemperatura)* Atuadores
        #limitarPercentual(valor)$ double
    }

    class ControleProporcional {
        -double kpNivel_
        -double kpTemperatura_
        +calcularAtuacao(...) Atuadores
    }

    class ControleLigaDesliga {
        -double histereseNivel_
        -double histereseTemperatura_
        -double potenciaLigado_
        +calcularAtuacao(...) Atuadores
    }

    class GerenciadorComando {
        +criarProximoComando(sessao, ultimoIdRegistrado, atuadores) ComandoAtuacao
    }

    class ComandoAtuacao {
        -int versao_
        -string sessao_
        -long long id_
        -Atuadores atuadores_
    }

    class ServicoSupervisor {
        -ConfiguracaoSupervisor _config
        -LeitorTelemetria _leitor
        -ValidadorTelemetria _validador
        -RepositorioHistorico _repositorio
        +atualizar(sessao_filtro) ResultadoSupervisao
    }

    class RepositorioHistorico {
        <<interface>>
        +registrar(registro)* bool
        +consultar_historico(sessao, limite)* list~RegistroTelemetria~
        +listar_sessoes()* list~str~
    }

    class RepositorioHistoricoSqlite {
        +registrar(registro) bool
        +consultar_historico(sessao, limite) list~RegistroTelemetria~
        +listar_sessoes() list~str~
    }

    class ExportadorCsv {
        +exportar(registros) str
    }

    PoliticaControle <|-- ControleProporcional
    PoliticaControle <|-- ControleLigaDesliga
    ControladorProcesso --> PoliticaControle
    ControladorProcesso --> GerenciadorComando
    GerenciadorComando ..> ComandoAtuacao
    RepositorioHistorico <|-- RepositorioHistoricoSqlite
    ServicoSupervisor --> RepositorioHistorico
    ExportadorCsv ..> RepositorioHistoricoSqlite
```

### Padrões aplicados

- **Strategy (`PoliticaControle`, `ControleProporcional`, `ControleLigaDesliga`):** permite alternar estratégias de controle mantendo a interface comum e testando cada política isoladamente. Alternativa mais simples: `if/else` direto no `ControladorProcesso` — descartada por dificultar extensão e testes isolados.
- **Command (`ComandoAtuacao`, `GerenciadorComando`, `PublicadorComando`):** encapsula solicitações de atuação com `id` incremental por sessão, correlacionando emissão com a confirmação em `ultimo_comando`. Alternativa mais simples: gravar apenas percentuais sem identificador — insuficiente para rastrear confirmação e evitar renovação indevida.
- **Repository (`RepositorioHistorico`, `RepositorioHistoricoSqlite`):** isola a persistência SQLite e a deduplicação por `(sessao, ciclo)` da interface Streamlit. Alternativa mais simples: manter histórico apenas em memória na sessão — perdido ao reiniciar a tela.

---

## 8. Persistência SQLite e exportação CSV

- O banco SQLite (`historico_supervisor.sqlite3` por padrão em `POO_DADOS`, ou definido por `POO_SQLITE_DB`) persiste os snapshots na tabela `historico_telemetria` com restrição `UNIQUE(sessao, ciclo)`.
- Releituras do mesmo `(sessao, ciclo)` ao atualizar a tela não duplicam registros; ciclos distintos no mesmo segundo permanecem registrados.
- A exportação CSV (`ExportadorCsv`) gera o conteúdo a partir dos registros consultados no histórico.

---

## 9. Matriz de testes e limitações conhecidas

| Objeto / Método | Requisito | Caso | Resultado esperado e estado preservado | Teste |
|---|---|---|---|---|
| `ControleProporcional::calcularAtuacao` | Política proporcional (`Strategy`) | **Comum e Fronteira:** valores dentro e fora de `[0, 100]` | Calcula atuação proporcional saturada em `[0, 100]`; sem estado mutável | `tests/cpp/autorais_controle.cpp` |
| `ControleLigaDesliga::calcularAtuacao` | Política com histerese | **Comum / Fronteira:** abaixo, dentro e acima da banda | Mantém estado dentro da histerese sem oscilar; alterna nas bordas | `tests/cpp/autorais_controle.cpp` |
| `ValidadorAquisicao` / `LeitorPlanta` | Validação e falhas de entrada | **Falha:** arquivo ausente ou JSON inválido | Retorna erro sem gerar telemetria nova nem sobrescrever snapshot válido | `tests/test_controlador.py` |
| `ValidadorTelemetria::validar` | Consistência tipo e unidade | **Falha:** unidade incompatível com tipo | Lança `ErroSupervisor` e rejeita medição | `tests/autorais_supervisor.py` |
| `RepositorioHistoricoSqlite` / `ExportadorCsv` | Histórico SQLite e CSV | **Comum / Fronteira:** duplicar `(sessao, ciclo)` + exportar CSV | Deduplica por `(sessao, ciclo)`; CSV exporta dados consultados | `tests/autorais_supervisor.py` |
| `supervisor/app.py` | Tela Streamlit (`AppTest`) | **Comum / Falha:** telemetria válida, ausente ou inválida | Exibe leituras reais ou `warning`/`error` visível | `tests/test_supervisor.py` |

- **Limitações conhecidas:** `ControladorProcesso` instancia colaboradores concretos internamente; `ValidadorAquisicao.cpp` utiliza parser JSON próprio sem biblioteca externa; extensão TCP opcional não implementada (operação por arquivos JSON locais).

---

## 10. Roteiro de demonstração

1. Iniciar planta, controlador e supervisório e observar o estado inicial.
2. Verificar emissão do comando, confirmação em `ultimo_comando` e efeito nas próximas leituras.
3. Comparar o comportamento das políticas `proporcional` e `liga-desliga`.
4. Demonstrar um alarme ativo e uma falha controlada seguida de recuperação.
5. Reiniciar a tela do supervisório para confirmar persistência no SQLite sem duplicação e exportar CSV.
6. Rodar `make test ETAPA=03 PYTHON=.venv/bin/python` e `make cobertura ETAPA=03 PYTHON=.venv/bin/python`, analisando `build/relatorios/cpp/index.html` e `build/relatorios/python/index.html`.

---

## 11. Contribuição da dupla, fluxo Git e registro de IA

- **Fluxo Git e PRs:** apenas `origin` apontando para o fork (sem `upstream`), com PRs para a `main` do próprio fork, atualização de `ETAPA_ATUAL` e registro de como as contribuições foram reunidas.
- **Fork de entrega:** `<URL_DO_FORK_DE_ENTREGA>`
- **Contribuições:**
  - **Luiz Gardiman:** implementação e ajustes recentes do controlador em C++ (`class` em `include/` e `src/`), módulos e interface do supervisório em Python/Streamlit (`__init__.py`, `configuracao.py`, `leitor_telemetria.py`, `validador_telemetria.py`, `repositorio_sqlite.py`, `exportador_csv.py`, `servico_supervisor.py`, `interface/componentes.py`, `app.py`), configuração/validação SQLite, testes autorais e documentação (`README.md` e `AI_LOG.md`).
  - **João Paixão:** elaboração do diagrama UML e revisão do código.
- **Registro de uso de IA:** ver [`AI_LOG.md`](AI_LOG.md).
~~~~[cite: 11]