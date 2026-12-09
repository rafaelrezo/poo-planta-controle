#include "erros/ErroControlador.hpp"

ErroControlador::ErroControlador(const std::string& mensagem)
    : std::runtime_error(mensagem) {}
