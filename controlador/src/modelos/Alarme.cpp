#include "modelos/Alarme.hpp"

#include <utility>

Alarme::Alarme(std::string codigo, std::string mensagem, std::string severidade)
    : codigo_(std::move(codigo)),
      mensagem_(std::move(mensagem)),
      severidade_(std::move(severidade)) {}

const std::string& Alarme::codigo() const { return codigo_; }
const std::string& Alarme::mensagem() const { return mensagem_; }
const std::string& Alarme::severidade() const { return severidade_; }
