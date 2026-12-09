#include "comunicacao/PublicadorTelemetria.hpp"

#include <sstream>

#include "comunicacao/EscritaAtomica.hpp"

void PublicadorTelemetria::publicar(const std::filesystem::path& destino, const Telemetria& telemetria) const {
    const DadosPlanta& d = telemetria.dados();
    const auto& alarmes = telemetria.alarmes();

    std::ostringstream oss;
    oss << "{\n"
        << "  \"versao\": " << d.versao() << ",\n"
        << "  \"sessao\": \"" << EscritaAtomica::escaparJson(d.sessao()) << "\",\n"
        << "  \"ciclo\": " << d.ciclo() << ",\n"
        << "  \"timestamp\": \"" << EscritaAtomica::escaparJson(d.timestamp()) << "\",\n"
        << "  \"leituras\": [";

    const auto& leituras = d.leituras();
    for (size_t i = 0; i < leituras.size(); ++i) {
        const auto& l = leituras[i];
        if (i > 0) oss << ", ";
        oss << "{\"tag\": \"" << EscritaAtomica::escaparJson(l.tag()) << "\", "
            << "\"tipo\": \"" << EscritaAtomica::escaparJson(l.tipo()) << "\", "
            << "\"valor\": ";
        if (l.valorValido()) oss << l.valor();
        else oss << "null";
        oss << ", \"unidade\": \"" << EscritaAtomica::escaparJson(l.unidade()) << "\", "
            << "\"status\": \"" << EscritaAtomica::escaparJson(l.status()) << "\"}";
    }

    oss << "],\n"
        << "  \"atuadores\": {\"bomba\": " << d.atuadores().bomba()
        << ", \"aquecedor\": " << d.atuadores().aquecedor() << "},\n"
        << "  \"ultimo_comando\": " << d.ultimoComando() << ",\n"
        << "  \"erro_comando\": "
        << (!d.temErroComando() ? "null" : ("\"" + EscritaAtomica::escaparJson(d.erroComando()) + "\"")) << ",\n"
        << "  \"motivo_seguro\": "
        << (!d.temMotivoSeguro() ? "null" : ("\"" + EscritaAtomica::escaparJson(d.motivoSeguro()) + "\"")) << ",\n"
        << "  \"alarmes\": [";

    for (size_t i = 0; i < alarmes.size(); ++i) {
        const auto& a = alarmes[i];
        if (i > 0) oss << ", ";
        oss << "{\"codigo\": \"" << EscritaAtomica::escaparJson(a.codigo()) << "\", "
            << "\"mensagem\": \"" << EscritaAtomica::escaparJson(a.mensagem()) << "\", "
            << "\"severidade\": \"" << EscritaAtomica::escaparJson(a.severidade()) << "\"}";
    }

    oss << "]\n}\n";
    EscritaAtomica::escrever(destino, oss.str());
}
