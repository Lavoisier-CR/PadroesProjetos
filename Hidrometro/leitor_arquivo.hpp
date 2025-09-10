#ifndef LEITOR_ARQUIVO_HPP
#define LEITOR_ARQUIVO_HPP

#include <string>
#include <vector>

class LeitorArquivo {
public:
    static std::vector<double> lerDadosVazao(const std::string& nomeArquivo);
    static bool arquivoExiste(const std::string& nomeArquivo);
};

#endif