#ifndef HIDROMETRO_HPP
#define HIDROMETRO_HPP

#include <string>
#include <vector>
#include <chrono>

#include <mutex>

class HidrometroDigital {
private:
    int simuladorId; // ID único para este hidrômetro
    std::string pastaSaida;


    double diametroEntrada;
    double diametroSaida;
    double vazaoAtual;       // mm³/s
    double volumeTotal;      // mm³
    std::chrono::steady_clock::time_point tempoInicial;
    std::chrono::steady_clock::time_point ultimaLeitura;
    
    bool verificarCondicoesAr(double vazao);

public:
    HidrometroDigital(int id, const std::string& pasta, double diamEntrada, double diamSaida);
    
    bool processarArquivoVazao(const std::string& nomeArquivo, std::mutex& cout_mutex);
    void atualizarVazao(double novaVazao);
    bool verificarPassagemAr();
    void gerarImagemHidrometro();
    void exibirDisplay(std::mutex& cout_mutex);
    double getVolumeTotal() const;
    double getVazaoAtual() const;
};

#endif