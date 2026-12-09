# Sistema Supervisório para Estação Didática de Controle de Nível e Temperatura da Água

**Integrantes:** Elisa Moreira Costa e Marina Moraes Silva

**Curso:** Engenharia de Controle e Automação — IFES Campus Serra

**Disciplina:** Programação Orientada a Objetos (POO)

---

## 1. Apresentação do projeto

O projeto consiste no desenvolvimento de um sistema de controle e supervisão de uma estação didática de reservação e condicionamento térmico de água.

O sistema integra três componentes principais: um simulador desenvolvido em Python, um controlador em C++17 e uma interface supervisória construída com Python e Streamlit.

A aplicação simula o funcionamento de uma estação de água, realizando a aquisição e validação das leituras dos sensores, o controle dos atuadores responsáveis pela operação da planta, o monitoramento de condições de alarme e a disponibilização de informações para acompanhamento por meio de uma interface gráfica.

A comunicação entre os componentes ocorre por meio de arquivos JSON, estabelecendo um contrato de comunicação e mantendo as responsabilidades de cada módulo separadas.

## 2. Objetivos

O projeto foi desenvolvido com o objetivo de aplicar conceitos de Programação Orientada a Objetos em um sistema integrado de automação e controle, utilizando como contexto uma estação didática de água.

Entre os principais objetivos estão:

- Desenvolver um controlador em C++17 para uma planta simulada.
- Integrar componentes desenvolvidos em C++ e Python.
- Aplicar validação e tratamento de dados recebidos por arquivos JSON.
- Implementar uma política de controle para os atuadores bomba e aquecedor.
- Desenvolver um sistema de alarmes para identificar condições operacionais.
- Implementar persistência e recuperação do estado do controlador.
- Gerenciar os comandos enviados à planta e suas confirmações.
- Construir um supervisório para visualizar leituras, atuadores e alarmes.
- Organizar as responsabilidades dos componentes para reduzir o acoplamento.
- Desenvolver testes autorais para verificar comportamentos comuns, limites e situações de falha.
- Avaliar a execução dos testes por meio de ferramentas de cobertura de código.

## 3. Decisões do projeto

Antes da implementação, a equipe definiu o cenário, as variáveis monitoradas, os atuadores, os objetivos do controle e os limites da simulação.

O documento completo das decisões está disponível em:

[Documento de decisões do projeto](DECISOES_DO_PROJETO.md)

### 3.1. Problema e cenário escolhido

O projeto representa uma estação didática que simula o controle do nível e da temperatura da água em um tanque.

O sistema permite acompanhar as variáveis monitoradas e observar a atuação dos dispositivos responsáveis pelo controle.

### 3.2. Variáveis monitoradas

| Variável | Identificação | Unidade |
|---|---|---|
| Nível da água | LT-01 | % |
| Temperatura da água | TT-01 | °C |

### 3.3. Atuadores

- **Bomba:** responsável pelo enchimento do tanque.
- **Aquecedor:** responsável pelo aquecimento da água.

Os dois atuadores são controlados de forma independente pelo controlador.

### 3.4. Objetivo do controle

Monitorar e controlar o nível e a temperatura da água, utilizando a política de controle implementada no projeto.

### 3.5. Estados e alarmes

O sistema acompanha as condições de funcionamento da planta, identificando situações de atenção e falhas nos sensores.

Os alarmes são classificados de acordo com sua severidade, permitindo diferenciar condições de aviso de situações críticas.

### 3.6. Limites da simulação

A estação é didática e simulada. Seus resultados representam o comportamento definido para fins de estudo e não se destinam ao controle de uma instalação real.

### 3.7. Organização escolhida

O projeto foi organizado em três componentes:

- Simulador da planta, desenvolvido em Python.
- Controlador, desenvolvido em C++17.
- Supervisório, desenvolvido em Python com Streamlit.

A comunicação entre os componentes ocorre por meio de arquivos JSON.

## 4. Arquitetura do sistema

O projeto está organizado em três componentes principais, cada um com responsabilidades específicas.

| Componente | Tecnologia | Responsabilidade |
|---|---|---|
| Planta didática | Python | Simular o processo, disponibilizar leituras e receber comandos de atuação. |
| Controlador | C++17 | Adquirir e validar dados, calcular ações de controle, gerenciar atuadores, alarmes e estado do sistema. |
| Supervisório | Python e Streamlit | Consultar a telemetria e apresentar as informações em uma interface gráfica. |

### 4.1. Fluxo de comunicação

```text
                 PLANTA DIDÁTICA
                       |
                       v
                  planta.json
                       |
                       v
                CONTROLADOR C++
                       |
              +--------+--------+
              |                 |
              v                 v
       telemetria.json   comando_planta.json
              |                 |
              v                 v
        SUPERVISÓRIO          PLANTA
         STREAMLIT
```

O funcionamento ocorre da seguinte maneira:

1. A planta simulada disponibiliza as leituras dos sensores no arquivo `planta.json`.
2. O controlador realiza a aquisição e validação dos dados recebidos.
3. A política de controle avalia as condições operacionais e determina as ações dos atuadores.
4. Os comandos são registrados em `comando_planta.json` para serem consumidos pela planta.
5. A planta recebe os comandos e disponibiliza a confirmação da atuação em uma aquisição posterior.
6. O controlador registra os resultados da execução em `telemetria.json`.
7. O supervisório consulta a telemetria e apresenta as informações ao usuário.

O controlador e o supervisório não precisam estabelecer comunicação direta entre si.

### 4.2. Responsabilidade dos arquivos

| Arquivo | Responsabilidade |
|---|---|
| `planta.json` | Contém as informações disponibilizadas pela planta para aquisição pelo controlador. |
| `comando_planta.json` | Armazena os comandos de atuação produzidos pelo controlador e destinados à planta. |
| `telemetria.json` | Armazena as informações produzidas pelo controlador para consulta do supervisório. |
| `controlador_estado.json` | Armazena informações necessárias para persistência e recuperação do estado interno do controlador. |

Os arquivos de comunicação ficam no diretório `dados/`.

Cada arquivo possui um único responsável pela escrita, evitando que diferentes módulos escrevam simultaneamente no mesmo arquivo.

A confirmação de um comando não ocorre apenas porque o arquivo foi gravado. A planta precisa aceitar o comando e informar seu identificador em `ultimo_comando`, juntamente com os valores dos atuadores efetivamente aplicados.

Os nomes, formatos e responsabilidades seguem as definições estabelecidas em `docs/CONTRATO.md`.

## 5. Controle da estação

O controlador foi desenvolvido em C++17 e é responsável por interpretar as informações recebidas da planta e determinar as ações necessárias para seu funcionamento.

Suas principais responsabilidades são:

- Realizar a aquisição das leituras dos sensores.
- Validar a estrutura e os valores recebidos por meio de arquivos JSON.
- Verificar a consistência dos dados antes de utilizá-los.
- Calcular a política de controle.
- Controlar a bomba e o aquecedor de forma independente.
- Identificar condições de alarme.
- Registrar e recuperar o estado do sistema.
- Gerenciar os comandos enviados à planta.
- Acompanhar a confirmação dos comandos.
- Gerar a telemetria utilizada pelo supervisório.

### 5.1. Política de controle

A classe `PoliticaControle` é responsável por calcular as ações dos atuadores a partir das leituras de nível e temperatura e dos valores de atuação atuais.

A política utiliza os seguintes limites:

| Variável | Condição | Ação |
|---|---|---|
| Nível | Menor ou igual a 45% | Liga a bomba em 100%. |
| Nível | Maior ou igual a 55% | Desliga a bomba. |
| Nível | Entre 45% e 55% | Mantém a atuação anterior. |
| Temperatura | Menor ou igual a 28 °C | Liga o aquecedor em 100%. |
| Temperatura | Maior ou igual a 32 °C | Desliga o aquecedor. |
| Temperatura | Entre 28 °C e 32 °C | Mantém a atuação anterior. |

Essa organização utiliza faixas de histerese para evitar acionamentos sucessivos dos atuadores quando as leituras ficam próximas aos limites de controle.

A bomba e o aquecedor são controlados independentemente. A política também verifica se os valores recebidos são finitos e estão dentro dos limites permitidos.

## 6. Sistema de alarmes

O controlador possui um mecanismo de avaliação de alarmes para identificar condições operacionais que exigem atenção ou intervenção.

As condições implementadas são:

| Código | Condição | Classificação |
|---|---|---|
| `NIVEL_BAIXO` | Nível abaixo de 30% | Aviso |
| `NIVEL_ALTO` | Nível acima de 80% | Aviso |
| `TEMPERATURA_ALTA` | Temperatura acima de 35 °C | Crítico |
| `FALHA_NIVEL` | Sensor de nível indisponível ou com falha | Crítico |
| `FALHA_TEMPERATURA` | Sensor de temperatura indisponível ou com falha | Crítico |

Os limites foram definidos como critérios didáticos para o projeto.

Os alarmes são avaliados durante a execução do controlador e suas informações são disponibilizadas na telemetria, no campo `alarmes`.

Mais de um alarme pode ser registrado simultaneamente. Quando as leituras estão normais, a lista de alarmes permanece vazia.

As regras e os critérios de avaliação estão documentados em `docs/ALARMES.md`.

## 7. Organização e padrões de projeto

Durante o desenvolvimento, foram utilizados princípios de organização orientada a objetos para separar responsabilidades, reduzir o acoplamento e facilitar a manutenção do código.

### 7.1. Separação de responsabilidades

O controlador possui componentes específicos para aquisição, política de controle, alarmes e gerenciamento do estado.

Essa organização evita concentrar todas as responsabilidades em uma única classe ou função e facilita a verificação individual dos comportamentos.

### 7.2. Política de controle

A classe `PoliticaControle` concentra as decisões relacionadas ao acionamento da bomba e do aquecedor.

A separação dessa lógica permite que as regras de controle sejam testadas independentemente da leitura dos arquivos JSON e da publicação da telemetria.

### 7.3. Gerenciamento de comandos

Os comandos de atuação são representados por dados estruturados em JSON, contendo versão, sessão, identificador e valores dos atuadores.

O gerenciamento do estado mantém o identificador pendente e acompanha a confirmação recebida da planta, evitando tratar uma solicitação gravada como uma atuação já executada.

### 7.4. Repository Pattern

O padrão Repository separa o acesso aos dados das demais regras da aplicação.

No supervisório, essa organização aparece na classe `RepositorioTelemetria`, localizada em `supervisor/repositorio_telemetria.py`.

Ela concentra a responsabilidade de abrir, carregar e validar a estrutura básica da telemetria, evitando misturar o acesso aos arquivos com a apresentação da interface gráfica.

## 8. Supervisório — Interface Streamlit

O supervisório foi desenvolvido em Python utilizando a biblioteca Streamlit.

Sua responsabilidade é apresentar os dados produzidos pelo controlador, sem executar diretamente a lógica de controle da estação.

A interface permite acompanhar:

- Leituras dos sensores.
- Valores de nível e temperatura da água.
- Estado da bomba e do aquecedor.
- Alarmes registrados.
- Identificação da sessão de execução.
- Número do ciclo de execução.
- Situação da telemetria recebida.

O supervisório utiliza o módulo `repositorio_telemetria.py` para carregar e validar os dados do arquivo `telemetria.json`.

Quando a telemetria não existe, apresenta uma mensagem informando que o arquivo não foi encontrado. Também trata situações de JSON inválido, estrutura incorreta e erros de leitura.

Essa separação permite que a lógica de apresentação seja independente das regras de controle implementadas em C++.

## 9. Tecnologias utilizadas

| Camada | Tecnologia |
|---|---|
| Controlador | C++17 |
| Planta didática | Python 3 |
| Supervisório | Python e Streamlit |
| Comunicação entre módulos | Arquivos JSON |
| Manipulação de JSON em C++ | nlohmann/json |
| Testes Python | unittest |
| Testes C++ | Testes autorais compilados pelo Makefile |
| Cobertura Python | coverage.py |
| Cobertura C++ | gcovr |
| Compilação | GNU Make |
| Controle de versão | Git e GitHub |
| Ambiente de desenvolvimento | Linux / WSL |

## 10. Estrutura do projeto

O repositório está organizado para separar os componentes da planta, do controlador, do supervisório, dos testes, da documentação e das ferramentas auxiliares.

```text
poo-planta-controle/
│
├── .github/
│   └── Workflows de integração contínua
│
├── controlador/
│   ├── main.cpp
│   ├── aquisicao.cpp
│   ├── aquisicao.hpp
│   └── include/
│       └── Cabeçalhos dos componentes
│
├── planta/
│   └── simulador.py
│
├── supervisor/
│   ├── app.py
│   └── repositorio_telemetria.py
│
├── tests/
│   ├── cpp/
│   │   └── Testes autorais em C++
│   ├── Testes Python
│   └── test_controlador.py
│
├── exemplos/
│   └── testes/
│
├── docs/
│   ├── CONTRATO.md
│   ├── TESTES.md
│   └── ALARMES.md
│
├── tools/
│   ├── testar.py
│   ├── cobertura.py
│   └── Ferramentas auxiliares
│
├── dados/
│   └── Arquivos JSON utilizados durante a execução
│
├── DECISOES_DO_PROJETO.md
├── README.md
├── AI_LOG.md
├── ETAPA_ATUAL
├── GUIA_DOCENTE.md
├── requirements.txt
├── requirements-dev.txt
└── Makefile
```

Os arquivos gerados durante a execução ficam no diretório `dados/`. Os diretórios de compilação e relatórios são gerados conforme a execução das ferramentas.

## 11. Como compilar e executar

Os comandos abaixo devem ser executados a partir da raiz do repositório.

### 11.1. Pré-requisitos

- Python 3.
- Compilador C++ com suporte a C++17.
- GNU Make.
- Biblioteca nlohmann/json.
- Git.

Para gerar relatórios de cobertura, também são necessários `coverage.py`, `gcovr` e `gcov` compatível com a versão do compilador.

### 11.2. Instalar as dependências do C++

No Ubuntu ou WSL, execute:

```bash
sudo apt-get update
sudo apt-get install -y build-essential make nlohmann-json3-dev
```

### 11.3. Preparar o ambiente Python

Criar o ambiente virtual:

```bash
python3 -m venv .venv
```

Instalar as dependências de desenvolvimento:

```bash
.venv/bin/python -m pip install -r requirements-dev.txt
```

Esse arquivo instala também as dependências principais do projeto, incluindo Streamlit, além das ferramentas de cobertura.

### 11.4. Compilar o controlador e os testes autorais

Na raiz do projeto, execute:

```bash
make build
```

O executável do controlador será gerado em:

```text
build/controlador
```

Os executáveis dos testes autorais C++ serão gerados no diretório:

```text
build/autorais/
```

### 11.5. Executar a planta

Para executar a simulação com um número definido de passos:

```bash
python3 -m planta.simulador --dados dados --passos 3 --intervalo 0 --seed 7
```

Também é possível executar a planta continuamente:

```bash
make planta
```

### 11.6. Executar o controlador

O controlador recebe o diretório de dados e processa uma aquisição por execução.

Para executar:

```bash
./build/controlador --dados dados --uma-vez
```

O controlador lê as informações disponibilizadas pela planta, realiza as validações necessárias, executa a política de controle, gerencia os comandos e registra os resultados nos arquivos correspondentes.

Para processar novas aquisições, execute novamente o controlador após a atualização dos dados da planta.

### 11.7. Abrir o supervisório

Com as dependências instaladas, execute:

```bash
make supervisor PYTHON=.venv/bin/python
```

O Streamlit exibirá um endereço local no terminal. Acesse esse endereço pelo navegador para visualizar o supervisório.

O diretório de dados utilizado pelo controlador e pelo supervisório deve ser o mesmo, permitindo que a interface localize a telemetria produzida durante a execução.

A variável `POO_DADOS` pode ser utilizada para indicar outro diretório de dados ao supervisório.

## 12. Testes realizados

Foram desenvolvidos testes autorais para verificar os principais comportamentos dos componentes implementados.

Os testes contemplam:

- Entradas válidas e inválidas.
- Valores de limite.
- Aquisição e validação dos dados.
- Regras de controle dos atuadores.
- Persistência e recuperação do estado.
- Alarmes e suas classificações.
- Gerenciamento e confirmação de comandos.
- Leitura e validação da telemetria.
- Comportamentos da planta e do supervisório.

Os testes verificam não apenas a execução dos métodos, mas também os resultados produzidos e a preservação do estado em situações nas quais uma operação não deve ser aceita.

### 12.1. Matriz de testes autorais

| Componente | Quantidade de casos | Principais verificações |
|---|---:|---|
| Alarmes | 8 | Limites de nível e temperatura, falhas de sensores e severidade. |
| Aquisição | 8 | Leitura de JSON, campos obrigatórios, tipos, limites e arquivos inválidos. |
| Estado | 11 | Persistência, recuperação, ciclos, sessão e confirmação de comandos. |
| Política de controle | 16 | Acionamento dos atuadores, limites, faixas intermediárias e entradas inválidas. |
| Repositório de telemetria | 5 | Leitura, validação da estrutura, JSON inválido e arquivo inexistente. |

Os testes também contemplam comportamentos de integração da planta e do supervisório.

### 12.2. Execução dos testes

Para executar a suíte de testes da etapa 03:

```bash
make test ETAPA=03 PYTHON=.venv/bin/python
```

Também é possível executar o script diretamente:

```bash
.venv/bin/python tools/testar.py --etapa 03 --controlador build/controlador --cpp-tests build/autorais
```

A execução verifica os testes fornecidos e os testes autorais desenvolvidos pela equipe.

Os testes autorais em C++ ficam em `tests/cpp/`, enquanto os testes Python ficam em `tests/`.

### 12.3. Cobertura de código

A cobertura de código permite observar quais partes da implementação foram executadas durante os testes.

Para gerar os relatórios:

```bash
make cobertura ETAPA=03 PYTHON=.venv/bin/python
```

Os relatórios são disponibilizados em:

```text
build/relatorios/
```

projeto/04-entrega
A organização dos relatórios é:

```text
build/relatorios/
├── cpp/
│   └── index.html
├── python/
│   └── index.html
└── LEIA-ME.md
```

A cobertura permite analisar a execução de linhas, funções e ramificações do código.

Ela é utilizada como ferramenta de análise da qualidade dos testes, mas não substitui a verificação dos comportamentos esperados. Uma linha executada não significa, necessariamente, que todas as suas condições e situações possíveis foram verificadas.

Os resultados podem variar conforme alterações na implementação e nos testes. Por isso, os relatórios gerados pela execução correspondente à entrega devem ser utilizados como referência.

## 13. Documentação complementar

O repositório possui documentos que detalham as regras, os contratos, as decisões e os critérios utilizados durante o desenvolvimento.

| Documento | Descrição |
|---|---|
| [Documento de decisões](DECISOES_DO_PROJETO.md) | Apresenta o cenário escolhido, as variáveis monitoradas, os atuadores, os objetivos do controle e os limites da simulação. |
| [Contrato de comunicação](docs/CONTRATO.md) | Define o contrato de comunicação entre a planta, o controlador e o supervisório. |
| [Testes](docs/TESTES.md) | Apresenta orientações, critérios e informações sobre os testes do projeto. |
| [Alarmes](docs/ALARMES.md) | Descreve as regras de avaliação e classificação dos alarmes. |
| [Registro de uso de IA](AI_LOG.md) | Registra a utilização de ferramentas de inteligência artificial como apoio ao desenvolvimento. |

## 14. Considerações finais

O desenvolvimento do projeto permitiu aplicar conceitos de Programação Orientada a Objetos em um sistema integrado de automação, envolvendo diferentes linguagens de programação e componentes com responsabilidades independentes.

A implementação possibilitou trabalhar com aquisição e validação de dados, políticas de controle, atuação de equipamentos, persistência de estado, tratamento de alarmes, comunicação por arquivos JSON e desenvolvimento de uma interface supervisória.

Além disso, a criação de testes autorais e a análise de cobertura contribuíram para verificar o comportamento dos componentes e identificar situações que exigem maior atenção durante o desenvolvimento.

O projeto demonstra a aplicação prática de conceitos de engenharia de software e automação em uma estação didática de controle de nível e temperatura da água.

## 15. Integrantes

**Elisa Moreira Costa**

**Marina Moraes Silva**

A biblioteca também é instalada automaticamente no GitHub Actions
durante a execução dos testes.

## Documentação do projeto

O documento de decisões apresenta o cenário escolhido pela equipe,
as variáveis monitoradas, os atuadores, os objetivos do controle
e os limites da simulação.

- [Documento de decisões do projeto](DECISOES_DO_PROJETO.md)

