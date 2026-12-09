#ifndef CONTROLE_PROPORCIONAL_HPP
#define CONTROLE_PROPORCIONAL_HPP

#include "controle/PoliticaControle.hpp"

class ControleProporcional : public PoliticaControle {
public:
    ControleProporcional(double kpNivel, double kpTemperatura);

    Atuadores calcularAtuacao(
        double nivelAtual,
        double temperaturaAtual,
        double setpointNivel,
        double setpointTemperatura
    ) override;

private:
    double kpNivel_;
    double kpTemperatura_;
};

#endif
