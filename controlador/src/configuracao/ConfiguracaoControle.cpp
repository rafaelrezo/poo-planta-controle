#include "configuracao/ConfiguracaoControle.hpp"

ConfiguracaoControle::ConfiguracaoControle(
    double setpointNivel,
    double setpointTemperatura,
    double kpNivel,
    double kpTemperatura
)
    : setpointNivel_(setpointNivel),
      setpointTemperatura_(setpointTemperatura),
      kpNivel_(kpNivel),
      kpTemperatura_(kpTemperatura) {}

double ConfiguracaoControle::setpointNivel() const { return setpointNivel_; }
double ConfiguracaoControle::setpointTemperatura() const { return setpointTemperatura_; }
double ConfiguracaoControle::kpNivel() const { return kpNivel_; }
double ConfiguracaoControle::kpTemperatura() const { return kpTemperatura_; }
