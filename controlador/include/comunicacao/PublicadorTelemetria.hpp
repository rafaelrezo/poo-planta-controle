#ifndef PUBLICADOR_TELEMETRIA_HPP
#define PUBLICADOR_TELEMETRIA_HPP

#include <filesystem>

#include "modelos/Telemetria.hpp"

class PublicadorTelemetria {
public:
    void publicar(const std::filesystem::path& destino, const Telemetria& telemetria) const;
};

#endif
