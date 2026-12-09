#ifndef COMANDO_ATUACAO_HPP
#define COMANDO_ATUACAO_HPP

#include <string>

#include "modelos/Atuadores.hpp"

class ComandoAtuacao {
public:
    ComandoAtuacao() = default;
    ComandoAtuacao(int versao, std::string sessao, long long id, const Atuadores& atuadores);

    int versao() const;
    const std::string& sessao() const;
    long long id() const;
    const Atuadores& atuadores() const;

private:
    int versao_ = 1;
    std::string sessao_;
    long long id_ = 0;
    Atuadores atuadores_;
};

#endif
