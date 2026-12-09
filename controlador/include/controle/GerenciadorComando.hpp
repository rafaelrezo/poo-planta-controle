#ifndef GERENCIADOR_COMANDO_HPP
#define GERENCIADOR_COMANDO_HPP

#include <string>

#include "modelos/Atuadores.hpp"
#include "modelos/ComandoAtuacao.hpp"

class GerenciadorComando {
public:
    ComandoAtuacao criarProximoComando(const std::string& sessao, long long ultimoIdRegistrado, const Atuadores& atuadores) const;
};

#endif
