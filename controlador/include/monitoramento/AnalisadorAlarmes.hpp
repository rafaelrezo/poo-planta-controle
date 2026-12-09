#ifndef ANALISADOR_ALARMES_HPP
#define ANALISADOR_ALARMES_HPP

#include <vector>

#include "modelos/Alarme.hpp"
#include "modelos/DadosPlanta.hpp"

class AnalisadorAlarmes {
public:
    std::vector<Alarme> analisar(const DadosPlanta& dados) const;
};

#endif
