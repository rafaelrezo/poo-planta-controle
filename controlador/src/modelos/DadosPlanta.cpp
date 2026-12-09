#include "modelos/DadosPlanta.hpp"

#include <utility>

int DadosPlanta::versao() const { return versao_; }
void DadosPlanta::setVersao(int v) { versao_ = v; }

const std::string& DadosPlanta::sessao() const { return sessao_; }
void DadosPlanta::setSessao(std::string s) { sessao_ = std::move(s); }

long long DadosPlanta::ciclo() const { return ciclo_; }
void DadosPlanta::setCiclo(long long c) { ciclo_ = c; }

const std::string& DadosPlanta::timestamp() const { return timestamp_; }
void DadosPlanta::setTimestamp(std::string ts) { timestamp_ = std::move(ts); }

const std::vector<Leitura>& DadosPlanta::leituras() const { return leituras_; }
void DadosPlanta::adicionarLeitura(const Leitura& l) { leituras_.push_back(l); }

const Atuadores& DadosPlanta::atuadores() const { return atuadores_; }
void DadosPlanta::setAtuadores(const Atuadores& a) { atuadores_ = a; }

long long DadosPlanta::ultimoComando() const { return ultimoComando_; }
void DadosPlanta::setUltimoComando(long long id) { ultimoComando_ = id; }

bool DadosPlanta::temErroComando() const { return temErroComando_; }
const std::string& DadosPlanta::erroComando() const { return erroComando_; }
void DadosPlanta::setErroComando(std::string err) {
    erroComando_ = std::move(err);
    temErroComando_ = true;
}

bool DadosPlanta::temMotivoSeguro() const { return temMotivoSeguro_; }
const std::string& DadosPlanta::motivoSeguro() const { return motivoSeguro_; }
void DadosPlanta::setMotivoSeguro(std::string motivo) {
    motivoSeguro_ = std::move(motivo);
    temMotivoSeguro_ = true;
}
