#include "controle/PoliticaControle.hpp"

#include <cmath>

double PoliticaControle::limitarPercentual(double valor) {
    if (!std::isfinite(valor) || valor < 0.0) return 0.0;
    if (valor > 100.0) return 100.0;
    return valor;
}
