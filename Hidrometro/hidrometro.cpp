#include "hidrometro.hpp"
#include "leitor_arquivo.hpp"
#include "gerador_imagem.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <cmath>

HidrometroDigital::HidrometroDigital(int id, const std::string& pasta, double diamEntrada, double diamSaida) 
    : simuladorId(id), pastaSaida(pasta), diametroEntrada(diamEntrada), diametroSaida(diamSaida), 
      vazaoAtual(0.0), volumeTotal(0.0) {
    tempoInicial = std::chrono::steady_clock::now();
    ultimaLeitura = tempoInicial;
    std::cout << "Hidrômetro inicializado com diâmetros: Entrada=" 
              << diamEntrada << "mm, Saída=" << diamSaida << "mm" << std::endl;
}

bool HidrometroDigital::processarArquivoVazao(const std::string& nomeArquivo, std::mutex& cout_mutex) {
    LeitorArquivo leitor;
    if (!leitor.arquivoExiste(nomeArquivo)) {
        std::cerr << "Erro: Arquivo " << nomeArquivo << " não encontrado!" << std::endl;
        return false;
    }
    
    std::vector<double> dadosVazao = leitor.lerDadosVazao(nomeArquivo);
    if (dadosVazao.empty()) {
        std::cerr << "Erro: Nenhum dado de vazão encontrado no arquivo!" << std::endl;
        return false;
    }
    
    std::cout << "Processando " << dadosVazao.size() << " leituras de vazão..." << std::endl;
    
    for (double vazao : dadosVazao) {
        if (vazao < 0 || vazao > 100) {
            std::cout << "Aviso: Vazão " << vazao << "mm³ fora do range permitido (0-100mm³)" << std::endl;
            vazao = std::max(0.0, std::min(100.0, vazao));
        }
        
        atualizarVazao(vazao);
        exibirDisplay(cout_mutex);
        
        { // Bloco para garantir que a saída do alerta não se misture
            std::lock_guard<std::mutex> lock(cout_mutex);
            if (verificarPassagemAr()) {
                std::cout << "ALERTA (Sim " << simuladorId << "): Possível passagem de ar detectada!" << std::endl;
            }
        }
        
        gerarImagemHidrometro();
        
        // Simula intervalo entre leituras
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    return true;
}

void HidrometroDigital::atualizarVazao(double novaVazao) {
    auto agora = std::chrono::steady_clock::now();
    std::chrono::duration<double> intervalo = agora - ultimaLeitura;
    double segundos = intervalo.count();
    
    // Atualiza volume total (integral da vazão no tempo)
    volumeTotal += vazaoAtual * segundos;
    vazaoAtual = novaVazao;
    ultimaLeitura = agora;
}

bool HidrometroDigital::verificarPassagemAr() {
    return verificarCondicoesAr(vazaoAtual);
}

bool HidrometroDigital::verificarCondicoesAr(double vazao) {
    // Detecta possíveis condições de ar baseado em variações bruscas
    // ou valores muito baixos com grandes diâmetros
    if (vazao < 5.0 && (diametroEntrada > 20.0 || diametroSaida > 20.0)) {
        return true;
    }
    
    // Vazão zero pode indicar ar ou parada total
    if (vazao == 0.0) {
        return false; // Não necessariamente ar, pode ser fechado
    }
    
    return false;
}

void HidrometroDigital::gerarImagemHidrometro() {
    // Chamada atualizada para incluir o ID
    GeradorImagem::gerarImagemHidrometro(simuladorId, pastaSaida, vazaoAtual, volumeTotal, 
                                        diametroEntrada, diametroSaida,
                                        verificarPassagemAr());
}

void HidrometroDigital::exibirDisplay(std::mutex& cout_mutex) {
    // Trava o mutex antes de escrever no console
    std::lock_guard<std::mutex> lock(cout_mutex);
    
    auto agora = std::chrono::steady_clock::now();
    std::chrono::duration<double> tempoTotal = agora - tempoInicial;
    
    std::cout << "\n=== LEITURA DO HIDRÔMETRO ===" << std::endl;
    std::cout << "Tempo decorrido: " << tempoTotal.count() << " segundos" << std::endl;
    std::cout << "Vazão atual: " << vazaoAtual << " mm³/s" << std::endl;
    std::cout << "Volume total: " << volumeTotal << " mm³" << std::endl;
    std::cout << "Diâmetros: Entrada=" << diametroEntrada << "mm, Saída=" << diametroSaida << "mm" << std::endl;
    std::cout << "Status: " << (verificarPassagemAr() ? "ALERTA - Possível ar" : "Normal") << std::endl;
    std::cout << "=============================" << std::endl;
}

double HidrometroDigital::getVolumeTotal() const {
    return volumeTotal;
}

double HidrometroDigital::getVazaoAtual() const {
    return vazaoAtual;
}