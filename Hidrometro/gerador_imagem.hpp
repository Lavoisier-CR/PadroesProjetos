#ifndef GERADOR_IMAGEM_HPP
#define GERADOR_IMAGEM_HPP

class GeradorImagem {
public:
    static void gerarImagemHidrometro(double vazao, double volumeTotal, 
                                     double diamEntrada, double diamSaida,
                                     bool hasAr);
};

#endif