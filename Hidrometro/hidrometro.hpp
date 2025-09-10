#ifndef HIDROMETRO_HPP
#define HIDROMETRO_HPP

#include <string>
#include <vector>
#include <chrono>

class HidrometroDigital {
private:
    double diametroEntrada;
    double diametroSaida;
    double vazaoAtual;       // mm³/s
    double volumeTotal;      // mm³
    std::chrono::steady_clock::time_point tempoInicial;
    std::chrono::steady_clock::time_point ultimaLeitura;
    
    bool verificarCondicoesAr(double vazao);

public:
    HidrometroDigital(double diamEntrada, double diamSaida);
    
    bool processarArquivoVazao(const std::string& nomeArquivo);
    void atualizarVazao(double novaVazao);
    bool verificarPassagemAr();
    void gerarImagemHidrometro();
    void exibirDisplay();
    double getVolumeTotal() const;
    double getVazaoAtual() const;
};

#endif