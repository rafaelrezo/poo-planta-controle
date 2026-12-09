#ifndef VALIDADOR_AQUISICAO_HPP
#define VALIDADOR_AQUISICAO_HPP

#include <string>

#include "modelos/DadosPlanta.hpp"

class ValidadorAquisicao {
public:
    DadosPlanta interpretarEValidar(const std::string& conteudoJson) const;
};

#endif
