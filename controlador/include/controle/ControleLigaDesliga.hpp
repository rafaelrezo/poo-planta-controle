#ifndef CONTROLE_LIGA_DESLIGA_HPP
#define CONTROLE_LIGA_DESLIGA_HPP

#include "controle/PoliticaControle.hpp"

class ControleLigaDesliga : public PoliticaControle {
public:
    ControleLigaDesliga(
        double histereseNivel,
        double histereseTemperatura,
        double potenciaLigado = 100.0
    );

    Atuadores calcularAtuacao(
        double nivelAtual,
        double temperaturaAtual,
        double setpointNivel,
        double setpointTemperatura
    ) override;

private:
    double histereseNivel_;
    double histereseTemperatura_;
    double potenciaLigado_;
    bool bombaLigada_;
    bool aquecedorLigado_;
};

#endif
