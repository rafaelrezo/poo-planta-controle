#ifndef DADOS_PLANTA_HPP
#define DADOS_PLANTA_HPP

#include <string>
#include <vector>

#include "modelos/Atuadores.hpp"
#include "modelos/Leitura.hpp"

class DadosPlanta {
public:
    DadosPlanta() = default;

    int versao() const;
    void setVersao(int v);

    const std::string& sessao() const;
    void setSessao(std::string s);

    long long ciclo() const;
    void setCiclo(long long c);

    const std::string& timestamp() const;
    void setTimestamp(std::string ts);

    const std::vector<Leitura>& leituras() const;
    void adicionarLeitura(const Leitura& l);

    const Atuadores& atuadores() const;
    void setAtuadores(const Atuadores& a);

    long long ultimoComando() const;
    void setUltimoComando(long long id);

    bool temErroComando() const;
    const std::string& erroComando() const;
    void setErroComando(std::string err);

    bool temMotivoSeguro() const;
    const std::string& motivoSeguro() const;
    void setMotivoSeguro(std::string motivo);

private:
    int versao_ = 0;
    std::string sessao_;
    long long ciclo_ = 0;
    std::string timestamp_;
    std::vector<Leitura> leituras_;
    Atuadores atuadores_;
    long long ultimoComando_ = 0;
    bool temErroComando_ = false;
    std::string erroComando_;
    bool temMotivoSeguro_ = false;
    std::string motivoSeguro_;
};

#endif
