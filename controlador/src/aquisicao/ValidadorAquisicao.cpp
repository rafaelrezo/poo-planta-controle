#include "aquisicao/ValidadorAquisicao.hpp"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <string>

#include "erros/ErroControlador.hpp"

namespace {

class LeitorJsonEstrito {
public:
    explicit LeitorJsonEstrito(const std::string& src) : src_(src), pos_(0) {}

    void pularEspacos() {
        while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_]))) {
            ++pos_;
        }
    }

    bool fim() {
        pularEspacos();
        return pos_ >= src_.size();
    }

    char espiar() {
        pularEspacos();
        if (pos_ >= src_.size()) throw ErroControlador("Fim inesperado de JSON");
        return src_[pos_];
    }

    char obter() {
        pularEspacos();
        if (pos_ >= src_.size()) throw ErroControlador("Fim inesperado de JSON");
        return src_[pos_++];
    }

    void esperar(char esperado) {
        char atual = obter();
        if (atual != esperado) {
            throw ErroControlador(std::string("Caractere JSON inesperado; esperado '") + esperado + "'");
        }
    }

    bool tentarNulo() {
        pularEspacos();
        if (src_.compare(pos_, 4, "null") == 0) {
            pos_ += 4;
            return true;
        }
        return false;
    }

    std::string lerString() {
        esperar('"');
        std::string saida;
        while (pos_ < src_.size()) {
            char c = src_[pos_++];
            if (c == '"') return saida;
            if (c == '\\') {
                if (pos_ >= src_.size()) throw ErroControlador("Sequencia de escape JSON incompleta");
                char esc = src_[pos_++];
                switch (esc) {
                    case '"': saida.push_back('"'); break;
                    case '\\': saida.push_back('\\'); break;
                    case '/': saida.push_back('/'); break;
                    case 'b': saida.push_back('\b'); break;
                    case 'f': saida.push_back('\f'); break;
                    case 'n': saida.push_back('\n'); break;
                    case 'r': saida.push_back('\r'); break;
                    case 't': saida.push_back('\t'); break;
                    default: saida.push_back(esc); break;
                }
            } else {
                saida.push_back(c);
            }
        }
        throw ErroControlador("String JSON nao terminada");
    }

    double lerNumero() {
        pularEspacos();
        size_t inicio = pos_;
        if (pos_ < src_.size() && (src_[pos_] == '-' || src_[pos_] == '+')) ++pos_;
        bool temDigito = false;
        while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) {
            temDigito = true;
            ++pos_;
        }
        if (pos_ < src_.size() && src_[pos_] == '.') {
            ++pos_;
            while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) {
                temDigito = true;
                ++pos_;
            }
        }
        if (pos_ < src_.size() && (src_[pos_] == 'e' || src_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < src_.size() && (src_[pos_] == '-' || src_[pos_] == '+')) ++pos_;
            bool temExp = false;
            while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) {
                temExp = true;
                ++pos_;
            }
            if (!temExp) throw ErroControlador("Expoente invalido em numero JSON");
        }
        if (!temDigito) throw ErroControlador("Numero JSON invalido");
        std::string token = src_.substr(inicio, pos_ - inicio);
        char* fimPtr = nullptr;
        double valor = std::strtod(token.c_str(), &fimPtr);
        if (fimPtr != token.c_str() + token.size() || !std::isfinite(valor)) {
            throw ErroControlador("Numero JSON fora de faixa ou nao finito");
        }
        return valor;
    }

    void ignorarValor() {
        pularEspacos();
        if (tentarNulo()) return;
        if (src_.compare(pos_, 4, "true") == 0) { pos_ += 4; return; }
        if (src_.compare(pos_, 5, "false") == 0) { pos_ += 5; return; }
        char c = espiar();
        if (c == '"') {
            (void)lerString();
        } else if (c == '[') {
            obter();
            if (espiar() == ']') { obter(); return; }
            while (true) {
                ignorarValor();
                char sep = obter();
                if (sep == ']') break;
                if (sep != ',') throw ErroControlador("Esperado ',' ou ']' em array JSON");
            }
        } else if (c == '{') {
            obter();
            if (espiar() == '}') { obter(); return; }
            while (true) {
                (void)lerString();
                esperar(':');
                ignorarValor();
                char sep = obter();
                if (sep == '}') break;
                if (sep != ',') throw ErroControlador("Esperado ',' ou '}' em objeto JSON");
            }
        } else {
            (void)lerNumero();
        }
    }

private:
    const std::string& src_;
    size_t pos_;
};

} // namespace

DadosPlanta ValidadorAquisicao::interpretarEValidar(const std::string& conteudoJson) const {
    LeitorJsonEstrito p(conteudoJson);
    if (p.espiar() != '{') {
        throw ErroControlador("planta.json deve conter um objeto JSON");
    }
    p.obter();
    if (p.espiar() == '}') {
        throw ErroControlador("planta.json esta vazio");
    }

    DadosPlanta dados;
    bool temVersao = false;
    bool temSessao = false;
    bool temCiclo = false;
    bool temTimestamp = false;
    bool temLeituras = false;
    bool temAtuadores = false;
    bool temUltimoComando = false;

    while (true) {
        std::string chave = p.lerString();
        p.esperar(':');

        if (chave == "versao") {
            double v = p.lerNumero();
            if (std::floor(v) != v || static_cast<int>(v) != 1) {
                throw ErroControlador("Campo 'versao' deve ser inteiro 1");
            }
            dados.setVersao(static_cast<int>(v));
            temVersao = true;
        } else if (chave == "sessao") {
            std::string s = p.lerString();
            if (s.empty()) throw ErroControlador("Campo 'sessao' nao pode ser vazio");
            dados.setSessao(s);
            temSessao = true;
        } else if (chave == "ciclo") {
            double c = p.lerNumero();
            if (std::floor(c) != c || c < 1.0) {
                throw ErroControlador("Campo 'ciclo' deve ser inteiro positivo");
            }
            dados.setCiclo(static_cast<long long>(c));
            temCiclo = true;
        } else if (chave == "timestamp") {
            std::string ts = p.lerString();
            if (ts.empty()) throw ErroControlador("Campo 'timestamp' nao pode ser vazio");
            dados.setTimestamp(ts);
            temTimestamp = true;
        } else if (chave == "leituras") {
            p.esperar('[');
            if (p.espiar() != ']') {
                while (true) {
                    p.esperar('{');
                    std::string tag, tipo, unidade, status;
                    double valor = 0.0;
                    bool valorValido = true;
                    bool temValor = false;

                    while (true) {
                        std::string lk = p.lerString();
                        p.esperar(':');
                        if (lk == "tag") tag = p.lerString();
                        else if (lk == "tipo") tipo = p.lerString();
                        else if (lk == "valor") {
                            if (p.tentarNulo()) {
                                valor = 0.0;
                                valorValido = false;
                            } else {
                                valor = p.lerNumero();
                                valorValido = true;
                            }
                            temValor = true;
                        } else if (lk == "unidade") unidade = p.lerString();
                        else if (lk == "status") status = p.lerString();
                        else p.ignorarValor();

                        char sep = p.obter();
                        if (sep == '}') break;
                        if (sep != ',') throw ErroControlador("Esperado ',' ou '}' em leitura");
                    }

                    if (!temValor || tag.empty() || tipo.empty()) {
                        throw ErroControlador("Leitura incompleta em planta.json");
                    }
                    if (status == "operando" && !valorValido) {
                        throw ErroControlador("Leitura em status 'operando' exige valor numerico");
                    }
                    dados.adicionarLeitura(Leitura(tag, tipo, valor, unidade, status, valorValido));

                    char sep = p.obter();
                    if (sep == ']') break;
                    if (sep != ',') throw ErroControlador("Esperado ',' ou ']' em leituras");
                }
            } else {
                p.obter();
            }
            temLeituras = true;
        } else if (chave == "atuadores") {
            p.esperar('{');
            double bomba = 0.0;
            double aquecedor = 0.0;
            bool temBomba = false;
            bool temAquecedor = false;

            while (true) {
                std::string ak = p.lerString();
                p.esperar(':');
                double av = p.lerNumero();
                if (av < 0.0 || av > 100.0) {
                    throw ErroControlador("Valor de atuador fora da faixa [0, 100]");
                }
                if (ak == "bomba") {
                    bomba = av;
                    temBomba = true;
                } else if (ak == "aquecedor") {
                    aquecedor = av;
                    temAquecedor = true;
                } else {
                    throw ErroControlador("Atuador desconhecido em planta.json");
                }

                char sep = p.obter();
                if (sep == '}') break;
                if (sep != ',') throw ErroControlador("Esperado ',' ou '}' em atuadores");
            }
            if (!temBomba || !temAquecedor) {
                throw ErroControlador("Atuadores obrigatorios ausentes");
            }
            dados.setAtuadores(Atuadores(bomba, aquecedor));
            temAtuadores = true;
        } else if (chave == "ultimo_comando") {
            double uc = p.lerNumero();
            if (std::floor(uc) != uc || uc < 0.0) {
                throw ErroControlador("Campo 'ultimo_comando' invalido");
            }
            dados.setUltimoComando(static_cast<long long>(uc));
            temUltimoComando = true;
        } else if (chave == "erro_comando") {
            if (!p.tentarNulo()) {
                dados.setErroComando(p.lerString());
            }
        } else if (chave == "motivo_seguro") {
            if (!p.tentarNulo()) {
                dados.setMotivoSeguro(p.lerString());
            }
        } else {
            p.ignorarValor();
        }

        char sep = p.obter();
        if (sep == '}') break;
        if (sep != ',') throw ErroControlador("Esperado ',' ou '}' no objeto raiz");
    }

    if (!p.fim()) {
        throw ErroControlador("Conteudo extra apos objeto JSON");
    }
    if (!temVersao || !temSessao || !temCiclo || !temTimestamp ||
        !temLeituras || !temAtuadores || !temUltimoComando) {
        throw ErroControlador("Campos obrigatorios ausentes em planta.json");
    }

    return dados;
}
