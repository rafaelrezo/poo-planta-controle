#ifndef CONTROLADOR_PROCESSO_HPP
#define CONTROLADOR_PROCESSO_HPP

#include <filesystem>

#include "aquisicao/LeitorPlanta.hpp"
#include "aquisicao/ValidadorAquisicao.hpp"
#include "comunicacao/ArmazenamentoEstado.hpp"
#include "comunicacao/PublicadorComando.hpp"
#include "comunicacao/PublicadorTelemetria.hpp"
#include "configuracao/ConfiguracaoControle.hpp"
#include "controle/GerenciadorComando.hpp"
#include "controle/PoliticaControle.hpp"
#include "controle/RastreadorCiclo.hpp"
#include "monitoramento/AnalisadorAlarmes.hpp"

class ControladorProcesso {
public:
    ControladorProcesso(const ConfiguracaoControle& config, PoliticaControle& politica);

    int executarCicloUnico(const std::filesystem::path& diretorioDados);

private:
    ConfiguracaoControle config_;
    PoliticaControle& politica_;
    LeitorPlanta leitor_;
    ValidadorAquisicao validador_;
    AnalisadorAlarmes analisadorAlarmes_;
    RastreadorCiclo rastreadorCiclo_;
    GerenciadorComando gerenciadorComando_;
    ArmazenamentoEstado armazenamentoEstado_;
    PublicadorComando publicadorComando_;
    PublicadorTelemetria publicadorTelemetria_;
};

#endif
