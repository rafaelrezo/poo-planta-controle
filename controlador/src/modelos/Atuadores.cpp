#include "modelos/Atuadores.hpp"

Atuadores::Atuadores(double bomba, double aquecedor)
    : bomba_(bomba), aquecedor_(aquecedor) {}

double Atuadores::bomba() const { return bomba_; }
double Atuadores::aquecedor() const { return aquecedor_; }
