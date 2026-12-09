#include "controle/ControleLigaDesliga.hpp"

ControleLigaDesliga::ControleLigaDesliga(
    double histereseNivel,
    double histereseTemperatura,
    double potenciaLigado
)
    : histereseNivel_(histereseNivel),
      histereseTemperatura_(histereseTemperatura),
      potenciaLigado_(limitarPercentual(potenciaLigado)),
      bombaLigada_(false),
      aquecedorLigado_(false) {}

Atuadores ControleLigaDesliga::calcularAtuacao(
    double nivelAtual,
    double temperaturaAtual,
    double setpointNivel,
    double setpointTemperatura
) {
    if (nivelAtual < setpointNivel - histereseNivel_) {
        bombaLigada_ = true;
    } else if (nivelAtual > setpointNivel + histereseNivel_) {
        bombaLigada_ = false;
    }

    if (temperaturaAtual < setpointTemperatura - histereseTemperatura_) {
        aquecedorLigado_ = true;
    } else if (temperaturaAtual > setpointTemperatura + histereseTemperatura_) {
        aquecedorLigado_ = false;
    }

    return Atuadores(
        bombaLigada_ ? potenciaLigado_ : 0.0,
        aquecedorLigado_ ? potenciaLigado_ : 0.0
    );
}
