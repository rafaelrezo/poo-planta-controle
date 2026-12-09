#ifndef ARMAZENAMENTO_ESTADO_HPP
#define ARMAZENAMENTO_ESTADO_HPP

#include <filesystem>
#include <string>

#include "modelos/EstadoControlador.hpp"

class ArmazenamentoEstado {
public:
    EstadoControlador carregar(const std::filesystem::path& caminhoEstado, const std::string& sessaoAtual) const;
    void salvar(const std::filesystem::path& caminhoEstado, const EstadoControlador& estado) const;
};

#endif
