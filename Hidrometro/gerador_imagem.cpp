#include "gerador_imagem.hpp"
#include <iostream>
#include <fstream>
#define _USE_MATH_DEFINES 
#include <cmath>
#include <ctime>

void GeradorImagem::gerarImagemHidrometro(int simuladorId, const std::string& pastaSaida, double vazao, double volumeTotal,
                                         double diamEntrada, double diamSaida,
                                         bool hasAr) {
    // Para este exemplo, vamos gerar um arquivo SVG simples
    // Em um projeto real, você usaria uma biblioteca como Cairo, OpenCV, etc.
    
    std::time_t agora = std::time(nullptr);
    // Modificado para incluir o ID do simulador no nome do arquivo
    std::string nomeArquivo = "hidrometro_sim" + std::to_string(simuladorId) + "_" + std::to_string(agora) + ".svg";

    // Constrói o caminho completo: "pasta/nome_do_arquivo.svg"
    std::string caminhoCompleto = pastaSaida + "/" + nomeArquivo;
    
    std::ofstream arquivo(caminhoCompleto);
    if (!arquivo.is_open()) {
        std::cerr << "Erro ao criar arquivo de imagem em " << caminhoCompleto << std::endl;
        return;
    }
    
    // Gera um SVG simples representando o hidrômetro
    arquivo << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << std::endl;
    arquivo << "<svg width=\"400\" height=\"300\" xmlns=\"http://www.w3.org/2000/svg\">" << std::endl;
    
    // Fundo
    arquivo << "<rect width=\"400\" height=\"300\" fill=\"#f0f0f0\"/>" << std::endl;
    
    // Mostrador
    arquivo << "<circle cx=\"200\" cy=\"150\" r=\"80\" fill=\"white\" stroke=\"black\"/>" << std::endl;
    
    // Ponteiro (ângulo baseado na vazão)
    double angulo = (vazao / 100.0) * 270.0 - 135.0; // -135° a +135°
    double radianos = angulo * M_PI / 180.0;
    int x2 = 200 + 60 * cos(radianos);
    int y2 = 150 + 60 * sin(radianos);
    
    arquivo << "<line x1=\"200\" y1=\"150\" x2=\"" << x2 << "\" y2=\"" << y2 
            << "\" stroke=\"red\" stroke-width=\"3\"/>" << std::endl;
    
    // Marcadores
    for (int i = 0; i <= 10; i++) {
        double marcadorAngulo = (i / 10.0) * 270.0 - 135.0;
        double marcadorRad = marcadorAngulo * M_PI / 180.0;
        int x1 = 200 + 70 * cos(marcadorRad);
        int y1 = 150 + 70 * sin(marcadorRad);
        int x2 = 200 + 75 * cos(marcadorRad);
        int y2 = 150 + 75 * sin(marcadorRad);
        
        arquivo << "<line x1=\"" << x1 << "\" y1=\"" << y1 << "\" x2=\"" << x2 
                << "\" y2=\"" << y2 << "\" stroke=\"black\"/>" << std::endl;
    }
    
    // Textos
    arquivo << "<text x=\"200\" y=\"100\" text-anchor=\"middle\" font-size=\"12\">"
            << "Vazão: " << vazao << " mm³/s</text>" << std::endl;
    arquivo << "<text x=\"200\" y=\"120\" text-anchor=\"middle\" font-size=\"12\">"
            << "Volume: " << (volumeTotal / 1000.0) << " cm³</text>" << std::endl;
    arquivo << "<text x=\"200\" y=\"140\" text-anchor=\"middle\" font-size=\"12\">"
            << "Diam: " << diamEntrada << "mm → " << diamSaida << "mm</text>" << std::endl;
    
    if (hasAr) {
        arquivo << "<text x=\"200\" y=\"250\" text-anchor=\"middle\" font-size=\"14\" fill=\"red\">"
                << "ALERTA: AR DETECTADO!</text>" << std::endl;
    }
    
    arquivo << "</svg>" << std::endl;
    arquivo.close();
; 
    
    std::cout << "Imagem gerada: " << nomeArquivo << std::endl;
}