#ifndef ESCRITA_ATOMICA_HPP
#define ESCRITA_ATOMICA_HPP

#include <filesystem>
#include <string>

class EscritaAtomica {
public:
    static void escrever(const std::filesystem::path& destino, const std::string& conteudo);
    static std::string escaparJson(const std::string& texto);
};

#endif
