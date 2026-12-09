#include "comunicacao/ArmazenamentoEstado.hpp"

#include <cctype>
#include <cstdlib>
#include <fstream>
#include <sstream>

#include "comunicacao/EscritaAtomica.hpp"

EstadoControlador ArmazenamentoEstado::carregar(const std::filesystem::path& caminhoEstado, const std::string& sessaoAtual) const {
    EstadoControlador padrao(sessaoAtual, 0, 0, 0.0, 0.0);
    if (!std::filesystem::exists(caminhoEstado)) {
        return padrao;
    }

    std::ifstream in(caminhoEstado, std::ios::binary);
    if (!in) return padrao;
    std::ostringstream ss;
    ss << in.rdbuf();
    std::string raw = ss.str();

    std::string sessao;
    long long ciclo = 0;
    long long idCmd = 0;
    double bomba = 0.0;
    double aquecedor = 0.0;

    auto extrairString = [&](const std::string& chave) -> bool {
        std::string busca = "\"" + chave + "\"";
        auto p = raw.find(busca);
        if (p == std::string::npos) return false;
        p = raw.find(':', p + busca.size());
        if (p == std::string::npos) return false;
        p = raw.find('"', p + 1);
        if (p == std::string::npos) return false;
        auto fim = raw.find('"', p + 1);
        if (fim == std::string::npos) return false;
        sessao = raw.substr(p + 1, fim - (p + 1));
        return true;
    };

    auto extrairNumero = [&](const std::string& chave, double& destino) -> bool {
        std::string busca = "\"" + chave + "\"";
        auto p = raw.find(busca);
        if (p == std::string::npos) return false;
        p = raw.find(':', p + busca.size());
        if (p == std::string::npos) return false;
        ++p;
        while (p < raw.size() && std::isspace(static_cast<unsigned char>(raw[p]))) ++p;
        char* fimPtr = nullptr;
        double v = std::strtod(raw.c_str() + p, &fimPtr);
        if (fimPtr == raw.c_str() + p) return false;
        destino = v;
        return true;
    };

    double dCiclo = 0.0, dId = 0.0;
    if (!extrairString("sessao") || sessao != sessaoAtual) {
        return padrao;
    }
    if (extrairNumero("ultimo_ciclo_processado", dCiclo)) ciclo = static_cast<long long>(dCiclo);
    if (extrairNumero("ultimo_id_comando", dId)) idCmd = static_cast<long long>(dId);
    (void)extrairNumero("ultima_bomba", bomba);
    (void)extrairNumero("ultimo_aquecedor", aquecedor);

    return EstadoControlador(sessao, ciclo, idCmd, bomba, aquecedor);
}

void ArmazenamentoEstado::salvar(const std::filesystem::path& caminhoEstado, const EstadoControlador& estado) const {
    std::ostringstream oss;
    oss << "{\n"
        << "  \"sessao\": \"" << EscritaAtomica::escaparJson(estado.sessao()) << "\",\n"
        << "  \"ultimo_ciclo_processado\": " << estado.ultimoCicloProcessado() << ",\n"
        << "  \"ultimo_id_comando\": " << estado.ultimoIdComando() << ",\n"
        << "  \"ultima_bomba\": " << estado.ultimaBomba() << ",\n"
        << "  \"ultimo_aquecedor\": " << estado.ultimoAquecedor() << "\n"
        << "}\n";
    EscritaAtomica::escrever(caminhoEstado, oss.str());
}
