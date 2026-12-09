#include "modelos/ComandoAtuacao.hpp"

#include <utility>

ComandoAtuacao::ComandoAtuacao(int versao, std::string sessao, long long id, const Atuadores& atuadores)
    : versao_(versao), sessao_(std::move(sessao)), id_(id), atuadores_(atuadores) {}

int ComandoAtuacao::versao() const { return versao_; }
const std::string& ComandoAtuacao::sessao() const { return sessao_; }
long long ComandoAtuacao::id() const { return id_; }
const Atuadores& ComandoAtuacao::atuadores() const { return atuadores_; }
