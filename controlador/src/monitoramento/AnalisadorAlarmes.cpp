#include "monitoramento/AnalisadorAlarmes.hpp"

std::vector<Alarme> AnalisadorAlarmes::analisar(const DadosPlanta& dados) const {
    std::vector<Alarme> alarmes;
    for (const auto& l : dados.leituras()) {
        if (l.status() != "operando" || !l.valorValido()) {
            alarmes.emplace_back("FALHA_LEITURA", "Leitura indisponivel em " + l.tag(), "critico");
            continue;
        }
        if (l.tipo() == "nivel") {
            if (l.valor() < 15.0) {
                alarmes.emplace_back("NIVEL_BAIXO", "Nivel abaixo da faixa definida", "aviso");
            } else if (l.valor() > 85.0) {
                alarmes.emplace_back("NIVEL_ALTO", "Nivel acima da faixa definida", "aviso");
            }
        } else if (l.tipo() == "temperatura") {
            if (l.valor() < 10.0) {
                alarmes.emplace_back("TEMP_BAIXA", "Temperatura abaixo da faixa definida", "aviso");
            } else if (l.valor() > 60.0) {
                alarmes.emplace_back("TEMP_ALTA", "Temperatura acima da faixa definida", "critico");
            }
        }
    }
    return alarmes;
}
