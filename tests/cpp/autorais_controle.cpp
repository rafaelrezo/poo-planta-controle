#include <cmath>
#include <iostream>
#include "controle/ControleLigaDesliga.hpp"
#include "controle/ControleProporcional.hpp"

int main() {
    ControleProporcional prop(2.0, 5.0);
    Atuadores a1 = prop.calcularAtuacao(40.0, 26.0, 50.0, 30.0);
    if (std::fabs(a1.bomba() - 20.0) > 1e-6 || std::fabs(a1.aquecedor() - 20.0) > 1e-6) {
        std::cerr << "Falha no calculo proporcional comum\n";
        return 1;
    }

    Atuadores aSat = prop.calcularAtuacao(-50.0, 100.0, 50.0, 30.0);
    if (std::fabs(aSat.bomba() - 100.0) > 1e-6 || std::fabs(aSat.aquecedor() - 0.0) > 1e-6) {
        std::cerr << "Falha na saturacao [0,100]\n";
        return 1;
    }

    ControleLigaDesliga onoff(2.0, 1.0, 100.0);
    Atuadores aOn = onoff.calcularAtuacao(45.0, 28.0, 50.0, 30.0);
    if (std::fabs(aOn.bomba() - 100.0) > 1e-6 || std::fabs(aOn.aquecedor() - 100.0) > 1e-6) {
        std::cerr << "Falha ao ligar abaixo da banda de histerese\n";
        return 1;
    }

    Atuadores aHold = onoff.calcularAtuacao(50.0, 30.0, 50.0, 30.0);
    if (std::fabs(aHold.bomba() - 100.0) > 1e-6 || std::fabs(aHold.aquecedor() - 100.0) > 1e-6) {
        std::cerr << "Falha ao manter estado dentro da histerese\n";
        return 1;
    }

    Atuadores aOff = onoff.calcularAtuacao(53.0, 32.0, 50.0, 30.0);
    if (std::fabs(aOff.bomba() - 0.0) > 1e-6 || std::fabs(aOff.aquecedor() - 0.0) > 1e-6) {
        std::cerr << "Falha ao desligar acima da banda de histerese\n";
        return 1;
    }

    std::cout << "OK: ControleProporcional e ControleLigaDesliga com class\n";
    return 0;
}
