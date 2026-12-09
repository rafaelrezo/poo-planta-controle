#include "controle/ControladorProcesso.hpp"

ControladorProcesso::ControladorProcesso(const ConfiguracaoControle& config, PoliticaControle& politica)
    : config_(config), politica_(politica) {}

int ControladorProcesso::executarCicloUnico(const std::filesystem::path& diretorioDados) {
    const auto caminhoPlanta = diretorioDados / "planta.json";
    const auto caminhoComando = diretorioDados / "comando_planta.json";
    const auto caminhoTelemetria = diretorioDados / "telemetria.json";
    const auto caminhoEstado = diretorioDados / "controlador_estado.json";

    std::string conteudoJson = leitor_.lerConteudo(caminhoPlanta);
    DadosPlanta dados = validador_.interpretarEValidar(conteudoJson);

    auto alarmes = analisadorAlarmes_.analisar(dados);
    Telemetria telemetria(dados, alarmes);
    publicadorTelemetria_.publicar(caminhoTelemetria, telemetria);

    EstadoControlador estado = armazenamentoEstado_.carregar(caminhoEstado, dados.sessao());
    long long maiorId = estado.ultimoIdComando();
    if (dados.ultimoComando() > maiorId) {
        maiorId = dados.ultimoComando();
    }

    if (rastreadorCiclo_.deveProcessarCiclo(
            dados.sessao(), dados.ciclo(), estado.sessao(), estado.ultimoCicloProcessado())) {
        double nivel = config_.setpointNivel();
        double temperatura = config_.setpointTemperatura();

        for (const auto& l : dados.leituras()) {
            if (l.status() == "operando" && l.valorValido()) {
                if (l.tipo() == "nivel") nivel = l.valor();
                else if (l.tipo() == "temperatura") temperatura = l.valor();
            }
        }

        Atuadores atuacaoDesejada = politica_.calcularAtuacao(
            nivel, temperatura, config_.setpointNivel(), config_.setpointTemperatura());

        ComandoAtuacao comando = gerenciadorComando_.criarProximoComando(
            dados.sessao(), maiorId, atuacaoDesejada);
        publicadorComando_.publicar(caminhoComando, comando);

        EstadoControlador novoEstado(
            dados.sessao(),
            dados.ciclo(),
            comando.id(),
            atuacaoDesejada.bomba(),
            atuacaoDesejada.aquecedor()
        );
        armazenamentoEstado_.salvar(caminhoEstado, novoEstado);
    }

    return 0;
}
