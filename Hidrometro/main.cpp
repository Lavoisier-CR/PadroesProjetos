#include "hidrometro.hpp"
#include <iostream>
#include <string>
#include <filesystem>
#include <vector>
#include <thread>
#include <mutex>

// Mutex global para proteger o std::cout
std::mutex cout_mutex;


// Esta é a função que cada thread irá executar
void rodar_simulador(int id, double diamEntrada, double diamSaida, const std::string& nomeArquivo) {

    // 1. Definir e criar a pasta de saída
    std::string pastaSaida = "simulador_" + std::to_string(id);
    std::filesystem::create_directory(pastaSaida); // Cria a pasta se ela não existir


    {
        // Usa o mutex para imprimir a mensagem de inicialização de forma segura
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "Iniciando Simulador " << id << " em uma nova thread..." << std::endl;
        std::cout << "  - Diâmetros: Entrada=" << diamEntrada << "mm, Saída=" << diamSaida << "mm" << std::endl;
        std::cout << "  - Arquivo de dados: " << nomeArquivo << std::endl;
    }


    // 2. Passar o nome da pasta para o construtor do hidrômetro
    HidrometroDigital hidrometro(id, pastaSaida, diamEntrada, diamSaida);
    // Cada thread cria seu próprio objeto HidrometroDigital

    
    // Processa o arquivo (o mutex é passado para ser usado internamente)
    if (!hidrometro.processarArquivoVazao(nomeArquivo, cout_mutex)) {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cerr << "Falha ao processar arquivo de vazão para o simulador " << id << "." << std::endl;
    }

    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "\nProcessamento concluído para o Simulador " << id << "!" << std::endl;
        std::cout << "Volume total medido (Sim " << id << "): " << hidrometro.getVolumeTotal() << " mm³" << std::endl;
    }
}

// Estrutura para guardar os dados de configuração de cada simulador
struct ConfiguracaoSimulador {
    int id;
    double dEntrada;
    double dSaida;
    std::string arquivo;
};

   
int main() {
    std::cout << "=== CONFIGURAÇÃO DO SIMULADOR DE HIDRÔMETROS MULTITHREAD ===" << std::endl;
    
    int numSimuladores;
    std::cout << "Digite o número de simuladores a serem executados (1-5): ";
    std::cin >> numSimuladores;

    if (numSimuladores < 1 || numSimuladores > 5) {
        std::cerr << "Erro: Número de simuladores deve ser entre 1 e 5." << std::endl;
        return 1;
    }

    std::vector<ConfiguracaoSimulador> configuracoes;
    
    // --- FASE 1: COLETA DE DADOS ---
    // Coleta os dados para todos os simuladores ANTES de iniciar qualquer um.
    for (int i = 1; i <= numSimuladores; ++i) {
        std::cout << "\n--- Configurando Simulador " << i << " ---" << std::endl;
        ConfiguracaoSimulador config;
        config.id = i;

        std::cout << "Digite o diâmetro do tubo de entrada (mm): ";
        std::cin >> config.dEntrada;
        
        std::cout << "Digite o diâmetro do tubo de saída (mm): ";
        std::cin >> config.dSaida;
        
        if (config.dEntrada <= 0 || config.dSaida <= 0) {
            std::cerr << "Erro: Diâmetros devem ser valores positivos!" << std::endl;
            return 1;
        }

        std::cout << "Digite o nome do arquivo com dados de vazão (ex: vazao.txt): ";
        std::cin >> config.arquivo;

        configuracoes.push_back(config);
    }

    // --- FASE 2: CRIAÇÃO DAS THREADS ---
    // Agora, com todos os dados coletados, disparamos as threads o mais rápido possível.
    std::vector<std::thread> threads;
    std::cout << "\n=======================================================" << std::endl;
    std::cout << "Configuração concluída. Disparando todas as threads..." << std::endl;
    std::cout << "=======================================================\n" << std::endl;

    for (const auto& config : configuracoes) {
        threads.emplace_back(rodar_simulador, config.id, config.dEntrada, config.dSaida, config.arquivo);
    }

    // --- FASE 3: ESPERAR A CONCLUSÃO ---
    // O programa principal espera aqui até que todas as threads terminem.
    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\nTodas as simulações foram concluídas." << std::endl;
    
    return 0;
}