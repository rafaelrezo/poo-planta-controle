#include "modelos/Leitura.hpp"

#include <utility>

Leitura::Leitura(std::string tag, std::string tipo, double valor, std::string unidade, std::string status, bool valorValido)
    : tag_(std::move(tag)),
      tipo_(std::move(tipo)),
      valor_(valor),
      unidade_(std::move(unidade)),
      status_(std::move(status)),
      valorValido_(valorValido) {}

const std::string& Leitura::tag() const { return tag_; }
const std::string& Leitura::tipo() const { return tipo_; }
double Leitura::valor() const { return valor_; }
const std::string& Leitura::unidade() const { return unidade_; }
const std::string& Leitura::status() const { return status_; }
bool Leitura::valorValido() const { return valorValido_; }
