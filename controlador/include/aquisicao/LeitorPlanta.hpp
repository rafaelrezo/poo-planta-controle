#ifndef LEITOR_PLANTA_HPP
#define LEITOR_PLANTA_HPP

#include <filesystem>
#include <string>

class LeitorPlanta {
public:
    std::string lerConteudo(const std::filesystem::path& caminhoPlanta) const;
};

#endif
