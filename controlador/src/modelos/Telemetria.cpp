#include "modelos/Telemetria.hpp"

#include <utility>

Telemetria::Telemetria(const DadosPlanta& dados, std::vector<Alarme> alarmes)
    : dados_(dados), alarmes_(std::move(alarmes)) {}

const DadosPlanta& Telemetria::dados() const { return dados_; }
const std::vector<Alarme>& Telemetria::alarmes() const { return alarmes_; }
