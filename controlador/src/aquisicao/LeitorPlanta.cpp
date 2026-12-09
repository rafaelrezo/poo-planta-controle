#include "aquisicao/LeitorPlanta.hpp"

#include <fstream>
#include <sstream>

#include "erros/ErroControlador.hpp"

std::string LeitorPlanta::lerConteudo(const std::filesystem::path& caminhoPlanta) const {
    std::ifstream in(caminhoPlanta, std::ios::binary);
    if (!in) {
        throw ErroControlador("Arquivo de planta ausente ou ilegivel: " + caminhoPlanta.string());
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}
