#ifndef TELEMETRIA_HPP
#define TELEMETRIA_HPP

#include <vector>

#include "modelos/Alarme.hpp"
#include "modelos/DadosPlanta.hpp"

class Telemetria {
public:
    Telemetria() = default;
    Telemetria(const DadosPlanta& dados, std::vector<Alarme> alarmes);

    const DadosPlanta& dados() const;
    const std::vector<Alarme>& alarmes() const;

private:
    DadosPlanta dados_;
    std::vector<Alarme> alarmes_;
};

#endif
