#ifndef CONFIGURACAO_CONTROLE_HPP
#define CONFIGURACAO_CONTROLE_HPP

class ConfiguracaoControle {
public:
    ConfiguracaoControle(
        double setpointNivel = 50.0,
        double setpointTemperatura = 30.0,
        double kpNivel = 2.0,
        double kpTemperatura = 5.0
    );

    double setpointNivel() const;
    double setpointTemperatura() const;
    double kpNivel() const;
    double kpTemperatura() const;

private:
    double setpointNivel_;
    double setpointTemperatura_;
    double kpNivel_;
    double kpTemperatura_;
};

#endif
