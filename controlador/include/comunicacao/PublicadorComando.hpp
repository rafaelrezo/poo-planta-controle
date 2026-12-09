#ifndef PUBLICADOR_COMANDO_HPP
#define PUBLICADOR_COMANDO_HPP

#include <filesystem>

#include "modelos/ComandoAtuacao.hpp"

class PublicadorComando {
public:
    void publicar(const std::filesystem::path& destino, const ComandoAtuacao& comando) const;
};

#endif
