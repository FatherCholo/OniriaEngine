#include "include/raylib.h"
#include <cmath>

int main() {
    // Configuración retro: Resolución baja, pantalla estable a 60 FPS
    const int anchoPantalla = 640;
    const int altoPantalla = 480;
    InitWindow(anchoPantalla, altoPantalla, "ONIRIA ENGINE v1.0 - El Umbral de Jacob");

    // Posición inicial de Jacob en el vacío (X, Y, Z)
    Vector3 posicionJacob = { 0.0f, 1.0f, 0.0f };
    
    // El Teléfono Flotante (Líneas vectoriales a 10 unidades en el eje Z)
    Vector3 posicionTelefono = { 0.0f, 1.0f, 10.0f };

    // Configuración de la cámara en primera persona (Los ojos de Jacob)
    Camera3D camara = { 0 };
    camara.position = posicionJacob;
    camara.target = (Vector3){ 0.0f, 1.0f, 1.0f }; // Mirando hacia el fondo
    camara.up = (Vector3){ 0.0f, 1.0f, 0.0f };    // El eje Y es "arriba"
    camara.fovy = 60.0f;                          // Campo de visión angular
    camara.projection = CAMERA_PERSPECTIVE;       // Perspectiva matemática 3D

    SetTargetFPS(60);

    float temporizadorParpadeo = 0.0f;

    // BUCLE PRINCIPAL DEL JUEGO
    while (!WindowShouldClose()) {
        temporizadorParpadeo += GetFrameTime();

        // 1. MECÁNICAS DE MOVIMIENTO PESADO (Estilo Walking Simulator Noventero)
        if (IsKeyDown(KEY_W)) posicionJacob.z += 0.05f;
        if (IsKeyDown(KEY_S)) posicionJacob.z -= 0.05f;
        if (IsKeyDown(KEY_A)) posicionJacob.x -= 0.05f;
        if (IsKeyDown(KEY_D)) posicionJacob.x += 0.05f;

        // Actualizamos la cámara para que se mueva con Jacob y mire al frente
        camara.position = posicionJacob;
        camara.target = (Vector3){ posicionJacob.x, posicionJacob.y, posicionJacob.z + 1.0f };

        // Calcular distancia matemática al objeto en tiempo real
        float distancia = std::abs(posicionTelefono.z - posicionJacob.z);

        // 2. RENDERIZADO GRÁFICO VECTORIAL
        BeginDrawing();
            ClearBackground(BLACK); // El vacío absoluto de la mente

            BeginMode3D(camara);
                
                // Efecto de inestabilidad psicológica en el color de neón
                Color colorNeon = GREEN;
                if (distancia < 5.0f && ((int)(temporizadorParpadeo * 8) % 2 == 0)) {
                    colorNeon = RED; // El teléfono se corrompe a rojo si Jacob se acerca
                }

                // DIBUJAR EL TELÉFONO ANÓMALO (Un cubo vectorial de líneas puras flotantes)
                // Usamos una función del motor para dibujar los bordes de un cubo en el espacio
                DrawCubeWires(posicionTelefono, 1.0f, 1.8f, 1.0f, colorNeon);

            EndMode3D();

            // Interfaz de texto inmersiva estilo terminal MS-DOS de Sierra
            DrawText("ONIRIA ENGINE // PROTOCOLO JACOB ACTIVE", 15, 15, 10, DARKGREEN);
            
            if (distancia > 0.5f) {
                DrawText("AVANZA CON 'W' HACIA EL PULSO VECTORIAL...", 15, 450, 10, GREEN);
            } else {
                // Cuando Jacob colisiona con el objeto
                DrawText(">>> CONTACTO ESTABLECIDO. LA REALIDAD SE DISUELVE.", 15, 450, 10, RED);
            }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
