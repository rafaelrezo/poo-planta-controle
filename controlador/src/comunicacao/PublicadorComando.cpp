#include "comunicacao/PublicadorComando.hpp"

#include <sstream>

#include "comunicacao/EscritaAtomica.hpp"

void PublicadorComando::publicar(const std::filesystem::path& destino, const ComandoAtuacao& comando) const {
    std::ostringstream oss;
    oss << "{\n"
        << "  \"versao\": " << comando.versao() << ",\n"
        << "  \"sessao\": \"" << EscritaAtomica::escaparJson(comando.sessao()) << "\",\n"
        << "  \"id\": " << comando.id() << ",\n"
        << "  \"atuadores\": {\"bomba\": " << comando.atuadores().bomba()
        << ", \"aquecedor\": " << comando.atuadores().aquecedor() << "}\n"
        << "}\n";
    EscritaAtomica::escrever(destino, oss.str());
}
