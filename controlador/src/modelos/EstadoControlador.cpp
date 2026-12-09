#include "modelos/EstadoControlador.hpp"

#include <utility>

EstadoControlador::EstadoControlador(std::string sessao, long long ultimoCiclo, long long ultimoIdComando, double ultimaBomba, double ultimoAquecedor)
    : sessao_(std::move(sessao)),
      ultimoCicloProcessado_(ultimoCiclo),
      ultimoIdComando_(ultimoIdComando),
      ultimaBomba_(ultimaBomba),
      ultimoAquecedor_(ultimoAquecedor) {}

const std::string& EstadoControlador::sessao() const { return sessao_; }
void EstadoControlador::setSessao(std::string s) { sessao_ = std::move(s); }

long long EstadoControlador::ultimoCicloProcessado() const { return ultimoCicloProcessado_; }
void EstadoControlador::setUltimoCicloProcessado(long long c) { ultimoCicloProcessado_ = c; }

long long EstadoControlador::ultimoIdComando() const { return ultimoIdComando_; }
void EstadoControlador::setUltimoIdComando(long long id) { ultimoIdComando_ = id; }

double EstadoControlador::ultimaBomba() const { return ultimaBomba_; }
void EstadoControlador::setUltimaBomba(double v) { ultimaBomba_ = v; }

double EstadoControlador::ultimoAquecedor() const { return ultimoAquecedor_; }
void EstadoControlador::setUltimoAquecedor(double v) { ultimoAquecedor_ = v; }
