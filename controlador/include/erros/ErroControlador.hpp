#ifndef ERRO_CONTROLADOR_HPP
#define ERRO_CONTROLADOR_HPP

#include <stdexcept>
#include <string>

class ErroControlador : public std::runtime_error {
public:
    explicit ErroControlador(const std::string& mensagem);
};

#endif
