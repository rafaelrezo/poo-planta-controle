#ifndef ALARME_HPP
#define ALARME_HPP

#include <string>

class Alarme {
public:
    Alarme() = default;
    Alarme(std::string codigo, std::string mensagem, std::string severidade);

    const std::string& codigo() const;
    const std::string& mensagem() const;
    const std::string& severidade() const;

private:
    std::string codigo_;
    std::string mensagem_;
    std::string severidade_;
};

#endif
