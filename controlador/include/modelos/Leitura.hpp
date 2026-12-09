#ifndef LEITURA_HPP
#define LEITURA_HPP

#include <string>

class Leitura {
public:
    Leitura() = default;
    Leitura(std::string tag, std::string tipo, double valor, std::string unidade, std::string status, bool valorValido = true);

    const std::string& tag() const;
    const std::string& tipo() const;
    double valor() const;
    const std::string& unidade() const;
    const std::string& status() const;
    bool valorValido() const;

private:
    std::string tag_;
    std::string tipo_;
    double valor_ = 0.0;
    std::string unidade_;
    std::string status_;
    bool valorValido_ = true;
};

#endif
