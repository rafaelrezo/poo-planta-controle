#ifndef RASTREADOR_CICLO_HPP
#define RASTREADOR_CICLO_HPP

#include <string>

class RastreadorCiclo {
public:
    bool deveProcessarCiclo(const std::string& sessaoAtual, long long cicloAtual, const std::string& ultimaSessao, long long ultimoCiclo) const;
};

#endif
