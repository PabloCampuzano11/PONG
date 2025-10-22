#include "raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450

#define PADDLE_WIDTH 12
#define PADDLE_HEIGHT 60
#define BALL_SIZE 13

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pong - Raylib");

    // Velocidad de la paleta y la bola
    const int paddleSpeed = 5;
    Vector2 ballSpeed = { 4, 4 };

    // Posiciones iniciales
    Rectangle player1 = { 50, SCREEN_HEIGHT/2 - PADDLE_HEIGHT/2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Rectangle player2 = { SCREEN_WIDTH - 50 - PADDLE_WIDTH, SCREEN_HEIGHT/2 - PADDLE_HEIGHT/2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Rectangle ball = { SCREEN_WIDTH/2 - BALL_SIZE/2, SCREEN_HEIGHT/2 - BALL_SIZE/2, BALL_SIZE, BALL_SIZE };

    // Marcadores
    int score1 = 0;
    int score2 = 0;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // --- Lógica ---

        // Movimiento jugador 1 (W y S)
        if (IsKeyDown(KEY_W) && player1.y > 0) player1.y -= paddleSpeed;
        if (IsKeyDown(KEY_S) && player1.y < SCREEN_HEIGHT - PADDLE_HEIGHT) player1.y += paddleSpeed;

        // Movimiento jugador 2 (Flechas arriba y abajo)
        if (IsKeyDown(KEY_UP) && player2.y > 0) player2.y -= paddleSpeed;
        if (IsKeyDown(KEY_DOWN) && player2.y < SCREEN_HEIGHT - PADDLE_HEIGHT) player2.y += paddleSpeed;

        // Movimiento de la bola
        ball.x += ballSpeed.x;
        ball.y += ballSpeed.y;

        // Rebote con el borde superior e inferior
        if (ball.y <= 0 || ball.y + BALL_SIZE >= SCREEN_HEIGHT) ballSpeed.y *= -1;

        // Rebote con las paletas
        if (CheckCollisionRecs(ball, player1) || CheckCollisionRecs(ball, player2)) {
            ballSpeed.x *= -1;
        }

        // Puntos
        if (ball.x <= 0) {
            score2++;
            ball.x = SCREEN_WIDTH/2 - BALL_SIZE/2;
            ball.y = SCREEN_HEIGHT/2 - BALL_SIZE/2;
            ballSpeed.x *= -1;
        }

        if (ball.x + BALL_SIZE >= SCREEN_WIDTH) {
            score1++;
            ball.x = SCREEN_WIDTH/2 - BALL_SIZE/2;
            ball.y = SCREEN_HEIGHT/2 - BALL_SIZE/2;
            ballSpeed.x *= -1;
        }

        // --- Dibujo ---
        BeginDrawing();
        ClearBackground(BLACK);

        // Paletas y bola
        DrawRectangleRec(player1, BLUE);
        DrawRectangleRec(player2, RED);
        DrawRectangleRec(ball, WHITE);

        // Línea del centro
        DrawLine(SCREEN_WIDTH/2, 0, SCREEN_WIDTH/2, SCREEN_HEIGHT, GRAY);

        // Marcador
        DrawText(TextFormat("%d", score1), SCREEN_WIDTH/4, 20, 40, WHITE);
        DrawText(TextFormat("%d", score2), 3 * SCREEN_WIDTH/4, 20, 40, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}