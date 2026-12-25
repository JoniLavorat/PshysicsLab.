
#include <raylib.h> // Biblioteca responsável pela janela, gráficos e teclado.

int main(void)
{
    // =========================================
    // 1. CONFIGURAÇÕES DA JANELA
    // =========================================

    const int largura = 1000; // Largura da janela em pixels.
    const int altura = 600;   // Altura da janela em pixels.

    InitWindow(largura, altura, "Physics Lab"); // Cria a janela.
    SetTargetFPS(60); // Limita a execução a 60 quadros por segundo.

    // =========================================
    // 2. PROPRIEDADES DA BOLA
    // =========================================

    float posicaoX = 500.0f; // Posição horizontal do centro da bola.
    float posicaoY = 100.0f; // Posição vertical do centro da bola.

    float velocidadeX = 0.0f; // Velocidade horizontal.
    float velocidadeY = 0.0f; // Velocidade vertical.

    float gravidade = 980.0f; // Aceleração gravitacional em pixels/s².

    float raio = 25.0f; // Raio da bola.
    float massa = 2.0f; // Massa ilustrativa da bola.

    float chao = 550.0f; // Altura do chão.
    float elasticidade = 0.8f; // Proporção da velocidade preservada no impacto.

    float atrito = 300.0f; // Intensidade da desaceleração horizontal.

    // =========================================
    // 3. LOOP PRINCIPAL
    // =========================================

    while (!WindowShouldClose())
    {
        // Tempo decorrido desde o último quadro.
        float delta = GetFrameTime();

        // =====================================
        // 4. CONTROLES DA GRAVIDADE
        // =====================================

        if (IsKeyDown(KEY_UP))
        {
            gravidade += 300.0f * delta;
        }

        if (IsKeyDown(KEY_DOWN))
        {
            gravidade -= 300.0f * delta;
        }

        if (gravidade < 0.0f)
        {
            gravidade = 0.0f;
        }

        if (gravidade > 3000.0f)
        {
            gravidade = 3000.0f;
        }

        // =====================================
        // 5. CONTROLES DA ELASTICIDADE
        // =====================================

        if (IsKeyDown(KEY_E))
        {
            elasticidade += 0.5f * delta;
        }

        if (IsKeyDown(KEY_Q))
        {
            elasticidade -= 0.5f * delta;
        }

        if (elasticidade < 0.0f)
        {
            elasticidade = 0.0f;
        }

        if (elasticidade > 1.0f)
        {
            elasticidade = 1.0f;
        }

        // =====================================
        // 6. CONTROLES DO ATRITO
        // =====================================

        if (IsKeyDown(KEY_T))
        {
            atrito += 200.0f * delta;
        }

        if (IsKeyDown(KEY_G))
        {
            atrito -= 200.0f * delta;
        }

        if (atrito < 0.0f)
        {
            atrito = 0.0f;
        }

        if (atrito > 2000.0f)
        {
            atrito = 2000.0f;
        }

        // =====================================
        // 7. MOVIMENTO HORIZONTAL
        // =====================================

        if (IsKeyDown(KEY_RIGHT))
        {
            velocidadeX += 500.0f * delta;
        }

        if (IsKeyDown(KEY_LEFT))
        {
            velocidadeX -= 500.0f * delta;
        }

        // Aplica desaceleração quando nenhuma seta é pressionada.
        if (!IsKeyDown(KEY_RIGHT) && !IsKeyDown(KEY_LEFT))
        {
            if (velocidadeX > 0.0f)
            {
                velocidadeX -= atrito * delta;

                if (velocidadeX < 0.0f)
                {
                    velocidadeX = 0.0f;
                }
            }

            if (velocidadeX < 0.0f)
            {
                velocidadeX += atrito * delta;

                if (velocidadeX > 0.0f)
                {
                    velocidadeX = 0.0f;
                }
            }
        }

        // Atualiza a posição horizontal.
        posicaoX += velocidadeX * delta;

        // Limite direito da janela.
        if (posicaoX + raio >= largura)
        {
            posicaoX = largura - raio;
            velocidadeX = 0.0f;
        }

        // Limite esquerdo da janela.
        if (posicaoX - raio <= 0)
        {
            posicaoX = raio;
            velocidadeX = 0.0f;
        }

        // =====================================
        // 8. MOVIMENTO VERTICAL
        // =====================================

        velocidadeY += gravidade * delta;

        posicaoY += velocidadeY * delta;

        // =====================================
        // 9. COLISÃO COM O CHÃO
        // =====================================

        if (posicaoY + raio >= chao)
        {
            posicaoY = chao - raio;

            velocidadeY = -velocidadeY * elasticidade;
        }

        // =====================================
        // 10. REINICIAR SIMULAÇÃO
        // =====================================

        if (IsKeyPressed(KEY_R))
        {
            posicaoX = 500.0f;
            posicaoY = 100.0f;

            velocidadeX = 0.0f;
            velocidadeY = 0.0f;
        }

        // =====================================
        // 11. CÁLCULOS DE ENERGIA
        // =====================================

        float energiaCinetica =
            0.5f * massa *
            (velocidadeX * velocidadeX + velocidadeY * velocidadeY);

        float alturaBola = chao - (posicaoY + raio);

        if (alturaBola < 0.0f)
        {
            alturaBola = 0.0f;
        }

        float energiaPotencial = massa * gravidade * alturaBola;

        float energiaMecanica = energiaCinetica + energiaPotencial;

        // =====================================
        // 12. DESENHO
        // =====================================

        BeginDrawing();

        ClearBackground(BLACK);

        // Chão.
        DrawLine(0, (int)chao, largura, (int)chao, WHITE);

        // Bola.
        DrawCircle(
            (int)posicaoX,
            (int)posicaoY,
            raio,
            SKYBLUE
        );

        // =====================================
        // 13. VETOR DE VELOCIDADE
        // =====================================

        Vector2 inicio = {
            posicaoX,
            posicaoY
        };

        Vector2 fim = {
            posicaoX + velocidadeX * 0.08f,
            posicaoY + velocidadeY * 0.08f
        };

        DrawLineEx(inicio, fim, 4.0f, RED);

        // =====================================
        // 14. HUD - INFORMAÇÕES
        // =====================================

        DrawText("PHYSICS LAB", 30, 30, 30, RAYWHITE);

        DrawText(
            TextFormat("Gravidade: %.1f px/s2", gravidade),
            30, 65, 20, GREEN
        );

        DrawText("SETA PARA CIMA: AUMENTAR GRAVIDADE", 30, 100, 16, RAYWHITE);
        DrawText("SETA PARA BAIXO: DIMINUIR GRAVIDADE", 30, 125, 16, RAYWHITE);

        DrawText(
            TextFormat("Elasticidade: %.2f", elasticidade),
            30, 155, 20, SKYBLUE
        );

        DrawText("E: Aumentar elasticidade", 30, 185, 16, RAYWHITE);
        DrawText("Q: Diminuir elasticidade", 30, 210, 16, RAYWHITE);

        DrawText(
            TextFormat("Atrito: %.1f", atrito),
            30, 240, 20, ORANGE
        );

        DrawText("T: Aumentar atrito", 30, 270, 16, RAYWHITE);
        DrawText("G: Diminuir atrito", 30, 295, 16, RAYWHITE);

        DrawText("SETA ESQUERDA/DIREITA: MOVIMENTAR", 30, 325, 16, RAYWHITE);
        DrawText("R: Reiniciar simulacao", 30, 350, 16, RAYWHITE);

        DrawText(
            TextFormat("Velocidade X: %.2f px/s", velocidadeX),
            30, 390, 20, SKYBLUE
        );

        DrawText(
            TextFormat("Velocidade Y: %.2f px/s", velocidadeY),
            30, 420, 20, SKYBLUE
        );

        DrawText(
            TextFormat("Energia cinetica: %.2f", energiaCinetica),
            30, 450, 20, GOLD
        );

        DrawText(
            TextFormat("Energia potencial: %.2f", energiaPotencial),
            30, 480, 20, ORANGE
        );

        DrawText(
            TextFormat("Energia mecanica: %.2f", energiaMecanica),
            30, 510, 20, GOLD
        );

        EndDrawing();
    }

    // =========================================
    // 15. ENCERRAMENTO
    // =========================================

    CloseWindow();

    return 0;
}
