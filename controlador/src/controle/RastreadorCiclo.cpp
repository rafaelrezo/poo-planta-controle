#include "controle/RastreadorCiclo.hpp"

bool RastreadorCiclo::deveProcessarCiclo(
    const std::string& sessaoAtual,
    long long cicloAtual,
    const std::string& ultimaSessao,
    long long ultimoCiclo
) const {
    if (sessaoAtual != ultimaSessao) {
        return cicloAtual > 0;
    }
    return cicloAtual > ultimoCiclo;
}
