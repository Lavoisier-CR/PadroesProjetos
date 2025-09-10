#include "hidrometro.hpp"
#include <iostream>
#include <string>

int main() {
    std::cout << "=== HIDRÔMETRO DIGITAL ===" << std::endl;
    
    double diamEntrada, diamSaida;
    
    std::cout << "Digite o diâmetro do tubo de entrada (mm): ";
    std::cin >> diamEntrada;
    
    std::cout << "Digite o diâmetro do tubo de saída (mm): ";
    std::cin >> diamSaida;
    
    if (diamEntrada <= 0 || diamSaida <= 0) {
        std::cerr << "Erro: Diâmetros devem ser valores positivos!" << std::endl;
        return 1;
    }
    
    HidrometroDigital hidrometro(diamEntrada, diamSaida);
    
    std::string nomeArquivo;
    std::cout << "Digite o nome do arquivo com dados de vazão: ";
    std::cin >> nomeArquivo;
    
    if (!hidrometro.processarArquivoVazao(nomeArquivo)) {
        std::cerr << "Falha ao processar arquivo de vazão." << std::endl;
        return 1;
    }
    
    std::cout << "\nProcessamento concluído!" << std::endl;
    std::cout << "Volume total medido: " << hidrometro.getVolumeTotal() << " mm³" << std::endl;
    
    return 0;
}