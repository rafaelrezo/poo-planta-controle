#ifndef POLITICA_CONTROLE_HPP
#define POLITICA_CONTROLE_HPP

#include "modelos/Atuadores.hpp"

class PoliticaControle {
public:
    virtual ~PoliticaControle() = default;

    virtual Atuadores calcularAtuacao(
        double nivelAtual,
        double temperaturaAtual,
        double setpointNivel,
        double setpointTemperatura
    ) = 0;

protected:
    static double limitarPercentual(double valor);
};

#endif
