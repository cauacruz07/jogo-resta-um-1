#ifndef PROJETO_H_INCLUDED
#define PROJETO_H_INCLUDED

#include "raylib.h"
#include <stdio.h>
#include <iostream>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>

// --- CONSTANTES ---
const int screenWidth = 900;
const int screenHeight = 600;
const int TAM = 7;
const int raio = 25;
const int diametro = raio * 2;
const int espaco = 10;
const int Movimentos[4][2] = {
    {-2, 0}, // Cima
    {+2, 0}, // Baixo
    {0, -2}, // Esquerda
    {0, +2}  // Direita
};
const int MAX_RANKING_SCORES = 5;

// --- ESTRUTURAS ---
typedef struct {
    int state;   // 0 = invalido, 1 = vazio, 2 = peça
    Vector2 pos; // posição X e Y
} Part;

typedef struct {
    bool state;
    Rectangle rect;
} botao;

// --- ENUMERADORES ---
enum Clique { CLIQUE_PRIMEIRO, CLIQUE_SEGUNDO };
enum Movimento { MOVIMENTO_VALIDO, MOVIMENTO_INVALIDO, MOVIMENTO_NENHUM };
enum GameState { STATE_START_SCREEN, STATE_GAMEPLAY, STATE_GAMEOVER };

// --- PROTÓTIPOS DE FUNÇÕES ---

// Funções principais de controle
void InicializaJogo();
void Atualiza_Imformacao();
void renderiza_Jogo();

// Funções de lógica de jogo
void Jogada();
bool verifica_vitoria();
bool ha_jogadas_possiveis();
// ADICIONADO DE VOLTA: Protótipo da sua função original
bool valida_Part(Part(&tabuleiro)[TAM][TAM], int It, int Jt, int* S);


// Funções de desenho
void desenha_tela_inicial();
void desenha_tela_jogo();
void Titulo(void);
void Emblema(void);
void Botoes(void);
void desenha_tabuleiro(Part (&tabuleiro)[TAM][TAM], int i_atual, int j_atual);
void desenha_cronometro();
void desenha_ranking();

// Funções de inicialização
void inicializa_tabuleiro(Part (&tabuleiro)[TAM][TAM]);

// Funções de cálculo e localização
int calcule_movimento(int i_inicial, int j_inicial, int i_final, int j_final);
bool localize_Part(Part (&tabuleiro)[TAM][TAM], int* ii, int* jj, int state = -1);

// Funções de Ranking
void salva_ranking();
void carrega_ranking();
void adiciona_tempo_ranking(float newTime);

#endif // PROJETO_H_INCLUDED
