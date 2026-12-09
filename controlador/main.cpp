#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

#include "configuracao/ConfiguracaoControle.hpp"
#include "controle/ControladorProcesso.hpp"
#include "controle/ControleLigaDesliga.hpp"
#include "controle/ControleProporcional.hpp"
#include "controle/PoliticaControle.hpp"

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--ajuda") {
        std::cout << "Uso: controlador --dados DIRETORIO [--uma-vez] [--modo proporcional|liga-desliga]\n";
        return 0;
    }

    std::filesystem::path diretorioDados = "dados";
    bool umaVez = false;
    std::string modo = "proporcional";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--dados" && i + 1 < argc) {
            diretorioDados = argv[++i];
        } else if (arg == "--uma-vez") {
            umaVez = true;
        } else if (arg == "--modo" && i + 1 < argc) {
            modo = argv[++i];
        } else {
            std::cerr << "Argumento invalido: " << arg << "\n";
            return 2;
        }
    }

    ConfiguracaoControle config(50.0, 30.0, 2.0, 5.0);
    std::unique_ptr<PoliticaControle> politica;
    if (modo == "liga-desliga") {
        politica = std::make_unique<ControleLigaDesliga>(2.0, 1.0, 100.0);
    } else {
        politica = std::make_unique<ControleProporcional>(config.kpNivel(), config.kpTemperatura());
    }

    ControladorProcesso processo(config, *politica);

    try {
        if (umaVez) {
            return processo.executarCicloUnico(diretorioDados);
        }
        while (true) {
            int rc = processo.executarCicloUnico(diretorioDados);
            if (rc != 0) return rc;
            std::system("sleep 1");
        }
    } catch (const std::exception& ex) {
        std::cerr << "Erro no controlador: " << ex.what() << "\n";
        return 1;
    }
}
