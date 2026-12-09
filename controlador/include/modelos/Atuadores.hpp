#ifndef ATUADORES_HPP
#define ATUADORES_HPP

class Atuadores {
public:
    Atuadores() = default;
    Atuadores(double bomba, double aquecedor);

    double bomba() const;
    double aquecedor() const;

private:
    double bomba_ = 0.0;
    double aquecedor_ = 0.0;
};

#endif
