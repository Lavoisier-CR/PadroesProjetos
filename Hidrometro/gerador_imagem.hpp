#ifndef GERADOR_IMAGEM_HPP
#define GERADOR_IMAGEM_HPP

#include <string> // Adicionado para std::string

class GeradorImagem {
public:
    static void gerarImagemHidrometro(int simuladorId, const std::string& pastaSaida, double vazao, double volumeTotal, 
                                     double diamEntrada, double diamSaida,
                                     bool hasAr);
};

#endif