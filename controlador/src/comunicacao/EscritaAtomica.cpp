#include "comunicacao/EscritaAtomica.hpp"

#include <fstream>
#include <sstream>

#include "erros/ErroControlador.hpp"

void EscritaAtomica::escrever(const std::filesystem::path& destino, const std::string& conteudo) {
    namespace fs = std::filesystem;
    if (!destino.parent_path().empty()) {
        fs::create_directories(destino.parent_path());
    }
    fs::path temporario = destino.parent_path() / ("." + destino.filename().string() + ".tmp");
    {
        std::ofstream out(temporario, std::ios::binary | std::ios::trunc);
        if (!out) {
            throw ErroControlador("Falha ao abrir arquivo temporario: " + temporario.string());
        }
        out.write(conteudo.data(), static_cast<std::streamsize>(conteudo.size()));
        out.flush();
        if (!out) {
            throw ErroControlador("Falha ao gravar arquivo temporario: " + temporario.string());
        }
    }
    fs::rename(temporario, destino);
}

std::string EscritaAtomica::escaparJson(const std::string& texto) {
    std::ostringstream oss;
    for (unsigned char c : texto) {
        switch (c) {
            case '"': oss << "\\\""; break;
            case '\\': oss << "\\\\"; break;
            case '\n': oss << "\\n"; break;
            case '\r': oss << "\\r"; break;
            case '\t': oss << "\\t"; break;
            default:
                if (c < 0x20) {
                    oss << "\\u00" << std::hex << static_cast<int>(c) << std::dec;
                } else {
                    oss << static_cast<char>(c);
                }
        }
    }
    return oss.str();
}
