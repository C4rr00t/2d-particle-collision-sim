#include <math.h>
#include <raylib.h>

#define WIDTH 1920
#define HEIGHT 1020
#define NUM_PARTICLES 200

typedef struct {
    float x, y, r, vx, vy;
} Particle;

Particle particles[NUM_PARTICLES];

float CalculateDistance(Particle *p1, Particle *p2) {
    return sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2));
}

void CalculateNewVelocities(Particle *p1, Particle *p2) {
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;
    float distance = CalculateDistance(p1, p2);
    float nx = dx / distance;
    float ny = dy / distance;
    float tx = -ny;
    float ty = nx;

    float v1n = p1->vx * nx + p1->vy * ny;
    float v1t = p1->vx * tx + p1->vy * ty;
    float v2n = p2->vx * nx + p2->vy * ny;
    float v2t = p2->vx * tx + p2->vy * ty;

    float v1n_new = v2n;
    float v2n_new = v1n;

    p1->vx = v1n_new * nx + v1t * tx;
    p1->vy = v1n_new * ny + v1t * ty;
    p2->vx = v2n_new * nx + v2t * tx;
    p2->vy = v2n_new * ny + v2t * ty;

    float overlap = (p1->r + p2->r) - distance;
    if (overlap > 0) {
        p1->x -= nx * overlap * 0.5f;
        p1->y -= ny * overlap * 0.5f;
        p2->x += nx * overlap * 0.5f;
        p2->y += ny * overlap * 0.5f;
    }
}

void CheckCollisions() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        Particle *p1 = &particles[i];
        for (int j = i + 1; j < NUM_PARTICLES; j++) {
            Particle *p2 = &particles[j];
            Vector2 c1 = {p1->x, p1->y};
            Vector2 c2 = {p2->x, p2->y};
            if (CheckCollisionCircles(c1, p1->r, c2, p2->r)) {
                CalculateNewVelocities(p1, p2);
            }
        }
    }
}

void UpdateParticle(Particle *p) {
    p->x += p->vx;
    p->y += p->vy;

    float x = p->x;
    float y = p->y;
    float r = p->r;

    if (x - r < 0) {
        p->x = r;
        p->vx *= -1;
    }
    if (x + r > WIDTH) {
        p->x = WIDTH - r;
        p->vx *= -1;
    }
    if (y - r < 0) {
        p->y = r;
        p->vy *= -1;
    }
    if (y + r > HEIGHT) {
        p->y = HEIGHT -r;
        p->vy *= -1;
    }
}

void DrawParticle(Particle *p) {
    DrawCircle(p->x, p->y, p->r, WHITE);
}

void UpdateParticles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        UpdateParticle(&particles[i]);
    }
    CheckCollisions();
}

void DrawParticles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        DrawParticle(&particles[i]);
    }
}

void InitParticles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].r = GetRandomValue(5, 20);
        particles[i].x = GetRandomValue(particles[i].r, WIDTH - particles[i].r);
        particles[i].y = GetRandomValue(particles[i].r, HEIGHT - particles[i].r);
        particles[i].vx = GetRandomValue(-5, 5);
        particles[i].vy = GetRandomValue(-5, 5);
    }
}

int main()
{
    InitWindow(WIDTH, HEIGHT, "Collisions Simulator");
    InitParticles();
    SetTargetFPS(100);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        UpdateParticles();
        DrawParticles();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
