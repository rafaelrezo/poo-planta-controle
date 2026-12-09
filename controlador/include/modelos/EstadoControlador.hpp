#ifndef ESTADO_CONTROLADOR_HPP
#define ESTADO_CONTROLADOR_HPP

#include <string>

class EstadoControlador {
public:
    EstadoControlador() = default;
    EstadoControlador(std::string sessao, long long ultimoCiclo, long long ultimoIdComando, double ultimaBomba, double ultimoAquecedor);

    const std::string& sessao() const;
    void setSessao(std::string s);

    long long ultimoCicloProcessado() const;
    void setUltimoCicloProcessado(long long c);

    long long ultimoIdComando() const;
    void setUltimoIdComando(long long id);

    double ultimaBomba() const;
    void setUltimaBomba(double v);

    double ultimoAquecedor() const;
    void setUltimoAquecedor(double v);

private:
    std::string sessao_;
    long long ultimoCicloProcessado_ = 0;
    long long ultimoIdComando_ = 0;
    double ultimaBomba_ = 0.0;
    double ultimoAquecedor_ = 0.0;
};

#endif
