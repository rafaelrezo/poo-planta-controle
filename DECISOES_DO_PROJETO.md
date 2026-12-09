# Documento de decisões do projeto

**Projeto:** Sistema Supervisório para Estação Didática de Controle de Nível e Temperatura da Água

**Integrantes:** Elisa Moreira Costa e Marina Moraes Silva

## 1. Problema e cenário

O projeto consiste em uma estação didática que simula o controle
do nível e da temperatura da água em um tanque.

O sistema permite acompanhar as variáveis monitoradas e observar
a atuação dos dispositivos responsáveis pelo controle.

## 2. Variáveis monitoradas

| Variável | Identificação | Unidade |
|---|---|---|
| Nível da água | LT-01 | % |
| Temperatura da água | TT-01 | °C |

## 3. Atuadores

- Bomba: responsável pelo enchimento do tanque.
- Aquecedor: responsável pelo aquecimento da água.

## 4. Objetivo do controle

Monitorar e controlar o nível e a temperatura da água,
utilizando as políticas de controle implementadas no projeto.

## 5. Estados e alarmes

O sistema acompanha as condições de funcionamento da planta,
identificando situações de atenção e falhas nos sensores.

Os estados e alarmes seguem as regras implementadas no controlador.

## 6. Limites da simulação

A estação é didática e simulada. Portanto, seus resultados
representam o comportamento definido para fins de estudo,
não sendo destinados ao controle de uma instalação real.

## 7. Organização do sistema

O projeto é dividido em três partes:

- Simulador da planta;
- Controlador desenvolvido em C++;
- Supervisório desenvolvido em Python com Streamlit.

A comunicação entre os componentes ocorre por meio de arquivos JSON.

Eu colo isso no Github??
