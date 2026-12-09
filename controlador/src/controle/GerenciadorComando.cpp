#include "controle/GerenciadorComando.hpp"

ComandoAtuacao GerenciadorComando::criarProximoComando(
    const std::string& sessao,
    long long ultimoIdRegistrado,
    const Atuadores& atuadores
) const {
    long long proximoId = (ultimoIdRegistrado < 0 ? 0 : ultimoIdRegistrado) + 1;
    return ComandoAtuacao(1, sessao, proximoId, atuadores);
}
