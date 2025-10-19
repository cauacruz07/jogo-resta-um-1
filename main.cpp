#include "raylib.h"
#include <locale.h>
#include "projeto.h"

// Declarações externas para configurar os botões no main
extern botao startButton;
extern botao resetButton;

int main(void)
{
    setlocale(LC_ALL, "Portuguese");

    // Inicialização da Janela
    InitWindow(screenWidth, screenHeight, "Resta Um");
    SetTargetFPS(60);

    // Configura os botões que serão usados no jogo
    startButton.rect = { screenWidth / 2 - 100, screenHeight / 1.5f, 200, 60 };
    resetButton.rect = { 700.0f, 520.0f, 120.0f, 50.0f };

    // Carrega os tempos salvos, se existirem
    carrega_ranking();

    // Loop principal do jogo
    while (!WindowShouldClose())
    {
        // ATUALIZAÇÃO: Processa toda a lógica do jogo (cliques, tempo, etc.)
        Atualiza_Imformacao();

        // DESENHO: Desenha tudo na tela
        BeginDrawing();
        renderiza_Jogo();
        EndDrawing();
    }

    // Finalização
    CloseWindow();
    return 0;
}
