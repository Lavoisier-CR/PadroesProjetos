#include "leitor_arquivo.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

std::vector<double> LeitorArquivo::lerDadosVazao(const std::string& nomeArquivo) {
    std::vector<double> dados;
    std::ifstream arquivo(nomeArquivo);
    
    if (!arquivo.is_open()) {
        std::cerr << "Erro ao abrir arquivo: " << nomeArquivo << std::endl;
        return dados;
    }
    
    std::string linha;
    while (std::getline(arquivo, linha)) {
        std::istringstream iss(linha);
        double valor;
        
        // Tenta ler como número
        if (iss >> valor) {
            dados.push_back(valor);
        }
    }
    
    arquivo.close();
    return dados;
}

bool LeitorArquivo::arquivoExiste(const std::string& nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);
    bool existe = arquivo.good();
    arquivo.close();
    return existe;
}