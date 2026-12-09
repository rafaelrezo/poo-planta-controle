#include "controle/ControleProporcional.hpp"

ControleProporcional::ControleProporcional(double kpNivel, double kpTemperatura)
    : kpNivel_(kpNivel), kpTemperatura_(kpTemperatura) {}

Atuadores ControleProporcional::calcularAtuacao(
    double nivelAtual,
    double temperaturaAtual,
    double setpointNivel,
    double setpointTemperatura
) {
    double erroNivel = setpointNivel - nivelAtual;
    double erroTemperatura = setpointTemperatura - temperaturaAtual;

    double bomba = limitarPercentual(kpNivel_ * erroNivel);
    double aquecedor = limitarPercentual(kpTemperatura_ * erroTemperatura);

    return Atuadores(bomba, aquecedor);
}
