#include "projeto.h"

// --- VARIÁVEIS GLOBAIS ---
Part tabuleiro[TAM][TAM];
int Ic = 0, Jc = 0;
int clique_atual = CLIQUE_PRIMEIRO;

int inicioX = screenWidth / 3.0;
int inicioY = screenHeight / 4.5;

botao startButton;
botao resetButton;

GameState gameState = STATE_START_SCREEN;
double startTime = 0;
double elapsedTime = 0;
bool gameWon = false;
bool timeRecorded = false;
bool gameOver = false;

float ranking[MAX_RANKING_SCORES];
int rankingCount = 0;

// --- FUNÇÕES DE RANKING ---
void salva_ranking() {
    std::ofstream outFile("ranking.dat");
    if (outFile.is_open()) {
        for (int i = 0; i < rankingCount; ++i) {
            outFile << ranking[i] << std::endl;
        }
        outFile.close();
    }
}

void carrega_ranking() {
    std::ifstream inFile("ranking.dat");
    rankingCount = 0;
    if (inFile.is_open()) {
        while (rankingCount < MAX_RANKING_SCORES && inFile >> ranking[rankingCount]) {
            rankingCount++;
        }
        inFile.close();
    }
}

void adiciona_tempo_ranking(float newTime) {
    if (rankingCount < MAX_RANKING_SCORES) {
        ranking[rankingCount] = newTime;
        rankingCount++;
    } else if (newTime < ranking[MAX_RANKING_SCORES - 1]) {
        ranking[MAX_RANKING_SCORES - 1] = newTime;
    }
    std::sort(ranking, ranking + rankingCount);
    salva_ranking();
}

// --- CONTROLE DE ESTADO ---
void InicializaJogo() {
    inicializa_tabuleiro(tabuleiro);
    startTime = GetTime();
    elapsedTime = 0;
    gameWon = false;
    gameOver = false;
    timeRecorded = false;
    Ic = 0; Jc = 0;
    clique_atual = CLIQUE_PRIMEIRO;
}

void Atualiza_Imformacao() {
    Vector2 mousePos = GetMousePosition();

    switch (gameState) {
        case STATE_START_SCREEN:
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePos, startButton.rect)) {
                gameState = STATE_GAMEPLAY;
                InicializaJogo();
            }
            break;

        case STATE_GAMEPLAY:
            if (!gameWon && !gameOver) {
                elapsedTime = GetTime() - startTime;
                Jogada();
                if (verifica_vitoria()) {
                    gameWon = true;
                } else if (!ha_jogadas_possiveis()) {
                    gameOver = true;
                }
            }
            if (gameWon && !timeRecorded) {
                adiciona_tempo_ranking(elapsedTime);
                timeRecorded = true;
            }
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePos, resetButton.rect)) {
                InicializaJogo();
            }
            break;
        case STATE_GAMEOVER:
             if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePos, resetButton.rect)) {
                gameState = STATE_GAMEPLAY;
                InicializaJogo();
            }
            break;
    }
}

// --- LÓGICA DO JOGO ---

void inicializa_tabuleiro(Part (&tabuleiro)[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            tabuleiro[i][j].pos = { (float)inicioX + i * (diametro + espaco), (float)inicioY + j * (diametro + espaco) };
            if ((i < 2 || i > 4) && (j < 2 || j > 4))
                tabuleiro[i][j].state = 0;
            else
                tabuleiro[i][j].state = 2;
        }
    }
    tabuleiro[3][3].state = 1;
}

void Jogada(void) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        // Ignora cliques no tabuleiro se o mouse estiver sobre o botão de reset
        if (CheckCollisionPointRec(GetMousePosition(), resetButton.rect)) return;

        if (clique_atual == CLIQUE_PRIMEIRO) {
            if (localize_Part(tabuleiro, &Ic, &Jc, 2)) {
                 clique_atual = CLIQUE_SEGUNDO;
            }
        } else {
            int Ifim = 0, jfim = 0;
            if (localize_Part(tabuleiro, &Ifim, &jfim, 1)) {
                int movimento = calcule_movimento(Ic, Jc, Ifim, jfim);
                if (movimento == MOVIMENTO_VALIDO) {
                    int i_alvo = (Ic + Ifim) / 2;
                    int j_alvo = (Jc + jfim) / 2;
                    if (tabuleiro[i_alvo][j_alvo].state == 2) {
                        tabuleiro[i_alvo][j_alvo].state = 1;
                        tabuleiro[Ifim][jfim].state = 2;
                        tabuleiro[Ic][Jc].state = 1;
                    }
                }
            } else if (localize_Part(tabuleiro, &Ifim, &jfim, 2)) {
                 Ic = Ifim; Jc = jfim;
                 return;
            }
            Ic = 0; Jc = 0;
            clique_atual = CLIQUE_PRIMEIRO;
        }
    }
}

bool valida_Part(Part(&tabuleiro)[TAM][TAM], int It, int Jt, int* S){
    int Id, Jd, Im,Jm;
    if(tabuleiro[It][Jt].state == 0 || tabuleiro[It][Jt].state == 1){
        return false;
    }
    for (int i = 0; i < 4; i++) {
        int Di = Movimentos[i][0];
        int Dj = Movimentos[i][1];

        Id = It + Di;
        Jd = Jt + Dj;
        Im = It + Di/2;
        Jm = Jt + Dj/2;

        if (Id >= 0 && Id < TAM && Jd >= 0 && Jd < TAM && Im >= 0 && Im < TAM && Jm >= 0 && Jm < TAM) {
             if ((tabuleiro[Id][Jd].state == 1 ) && (tabuleiro[Im][Jm].state == 2)){
                *S = i;
                return true;
            }
        }
    }
    return false;
}

bool verifica_vitoria() {
    int pecasRestantes = 0;
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (tabuleiro[i][j].state == 2) pecasRestantes++;
        }
    }
    return pecasRestantes == 1;
}

bool ha_jogadas_possiveis() {
    int dummy_s;
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (tabuleiro[i][j].state == 2) {
                if (valida_Part(tabuleiro, i, j, &dummy_s)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// --- FUNÇÕES DE DESENHO ---

void Emblema(void) {
    DrawText("Resta Um", screenWidth / 2 - MeasureText("Resta Um", 100) / 2, screenHeight / 3, 100, BLACK);
}

void Titulo(void) {
    DrawText("----- RESTA UM -----", screenWidth / 2 - MeasureText("----- RESTA UM -----", 30) / 2, 40, 30, BLACK);
}

void Botoes(void) {
    DrawRectangleRec(resetButton.rect, BLUE);
    DrawText("RESET", resetButton.rect.x + 25, resetButton.rect.y + 15, 20, WHITE);
}

void desenha_tabuleiro(Part (&tabuleiro)[TAM][TAM], int i_atual, int j_atual) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (tabuleiro[i][j].state == 0) continue;
            Color cor = (tabuleiro[i][j].state == 1) ? LIGHTGRAY : BEIGE;
            DrawCircleV(tabuleiro[i][j].pos, raio, cor);
            DrawCircleLinesV(tabuleiro[i][j].pos, raio, BLACK);

            if (i == i_atual && j == j_atual) {
                for (int k = 0; k < 4; k++) {
                    // CORREÇÃO AQUI: Usando uma variável "dummy" para evitar o loop infinito.
                    int dummy_k = k;
                    DrawCircleLinesV(tabuleiro[i][j].pos, raio + k, (valida_Part(tabuleiro, i, j, &dummy_k)) ? GREEN : RED);
                }
            }
        }
    }
}

void desenha_cronometro() {
    int minutes = (int)elapsedTime / 60;
    int seconds = (int)elapsedTime % 60;
    DrawText(TextFormat("TEMPO: %02d:%02d", minutes, seconds), screenWidth - 200, 20, 20, LIME);
}

void desenha_ranking() {
    DrawText("RANKING", 20, 450, 20, GOLD);
    if (rankingCount == 0) {
        DrawText("Nenhum tempo.", 20, 480, 20, LIGHTGRAY);
    } else {
        for (int i = 0; i < rankingCount; i++) {
            int minutes = (int)ranking[i] / 60;
            int seconds = (int)ranking[i] % 60;
            DrawText(TextFormat("JOGADOR %d: %02d:%02d", i + 1, minutes, seconds), 20, 480 + (i * 25), 20, LIGHTGRAY);
        }
    }
}

void desenha_tela_inicial() {
    Emblema();
    DrawRectangleRec(startButton.rect, BLUE);
    DrawText("START", startButton.rect.x + 55, startButton.rect.y + 15, 30, BLACK);
}

void desenha_tela_jogo() {
    Titulo();
    Botoes();
    desenha_cronometro();
    desenha_ranking();

    int i_atual = 0, j_atual = 0;
    localize_Part(tabuleiro, &i_atual, &j_atual, -1);
    desenha_tabuleiro(tabuleiro, i_atual, j_atual);

    if (gameWon) {
        DrawText("VOCÊ VENCEU!", screenWidth/2 - MeasureText("VOCÊ VENCEU!", 30)/2, 100, 30, GOLD);
    } else if (gameOver) {
        DrawText("GAME OVER", screenWidth/2 - MeasureText("GAME OVER", 50)/2, 100, 50, RED);
    }
}

void renderiza_Jogo() {
    ClearBackground(BROWN);
    switch (gameState) {
        case STATE_START_SCREEN:
            desenha_tela_inicial();
            break;
        case STATE_GAMEPLAY:
        case STATE_GAMEOVER:
            desenha_tela_jogo();
            break;
    }
}

// --- FUNÇÕES DE CÁLCULO ---
int calcule_movimento(int Ic, int Jc, int Ifim, int jfim) {
    if (Ic == Ifim && Jc == jfim) return MOVIMENTO_NENHUM;
    if (Ic != Ifim && Jc != jfim) return MOVIMENTO_INVALIDO;
    if (abs(Ifim - Ic) == 2 || abs(jfim - Jc) == 2) return MOVIMENTO_VALIDO;
    return MOVIMENTO_INVALIDO;
}

bool localize_Part(Part (&tabuleiro)[TAM][TAM], int* ii, int* jj, int state) {
    Vector2 Mouse = GetMousePosition();
    double menor = raio;
    bool found = false;
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (tabuleiro[i][j].state != 0 && (tabuleiro[i][j].state == state || state == -1)) {
                double a = tabuleiro[i][j].pos.x - Mouse.x;
                double b = tabuleiro[i][j].pos.y - Mouse.y;
                double c = sqrt(pow(a, 2) + pow(b, 2));
                if (c < menor) {
                    *ii = i; *jj = j;
                    menor = c;
                    found = true;
                }
            }
        }
    }
    return found;
}
