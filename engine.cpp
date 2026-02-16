#include <SDL2/SDL.h>
#include <iostream>
#include <vector>

const int WIDTH = 800;
const int HEIGHT = 600;

struct Transform {
    float x, y, w, h;
};

struct Velocity {
    float vx, vy;
};

struct Sprite {
    SDL_Color color;
};

class Entity {
public:
    Transform transform;
    Velocity velocity;
    Sprite sprite;
    bool isPlayer;

    Entity(float x, float y, float w, float h, SDL_Color c, bool player=false) {
        transform = {x,y,w,h};
        velocity = {0,0};
        sprite = {c};
        isPlayer = player;
    }
};

class Camera {
public:
    float x = 0, y = 0;
};

class Scene {
public:
    std::vector<Entity> entities;
    Camera camera;

    void addEntity(const Entity& e) {
        entities.push_back(e);
    }
};

bool checkCollision(const Transform& a, const Transform& b) {
    return (a.x < b.x + b.w &&
            a.x + a.w > b.x &&
            a.y < b.y + b.h &&
            a.y + a.h > b.y);
}

class Engine {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool running;
    Scene scene;
    Uint32 lastTick;

public:
    Engine() : window(nullptr), renderer(nullptr), running(false) {}

    bool init() {
        if (SDL_Init(SDL_INIT_VIDEO) < 0) return false;

        window = SDL_CreateWindow("Advanced C++ Game Engine",
                                  SDL_WINDOWPOS_CENTERED,
                                  SDL_WINDOWPOS_CENTERED,
                                  WIDTH, HEIGHT, 0);

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

        scene.addEntity(Entity(100,100,50,50,{255,0,0},true));
        scene.addEntity(Entity(400,200,80,80,{0,255,0}));
        scene.addEntity(Entity(600,300,60,60,{0,0,255}));

        running = true;
        lastTick = SDL_GetTicks();
        return true;
    }

    void input() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        const Uint8* keys = SDL_GetKeyboardState(NULL);
        for (auto& e : scene.entities) {
            if (e.isPlayer) {
                e.velocity.vx = 0;
                e.velocity.vy = 0;
                if (keys[SDL_SCANCODE_RIGHT]) e.velocity.vx = 200;
                if (keys[SDL_SCANCODE_LEFT])  e.velocity.vx = -200;
                if (keys[SDL_SCANCODE_UP])    e.velocity.vy = -200;
                if (keys[SDL_SCANCODE_DOWN])  e.velocity.vy = 200;
            }
        }
    }

    void update(float deltaTime) {
        for (auto& e : scene.entities) {
            e.transform.x += e.velocity.vx * deltaTime;
            e.transform.y += e.velocity.vy * deltaTime;
        }

        for (size_t i=0;i<scene.entities.size();i++) {
            for (size_t j=i+1;j<scene.entities.size();j++) {
                if (checkCollision(scene.entities[i].transform,
                                   scene.entities[j].transform)) {
                    scene.entities[i].velocity.vx = 0;
                    scene.entities[i].velocity.vy = 0;
                }
            }
        }

        for (auto& e : scene.entities) {
            if (e.isPlayer) {
                scene.camera.x = e.transform.x - WIDTH/2;
                scene.camera.y = e.transform.y - HEIGHT/2;
            }
        }
    }

    void render() {
        SDL_SetRenderDrawColor(renderer, 20,20,20,255);
        SDL_RenderClear(renderer);

        for (auto& e : scene.entities) {
            SDL_Rect rect = {
                (int)(e.transform.x - scene.camera.x),
                (int)(e.transform.y - scene.camera.y),
                (int)e.transform.w,
                (int)e.transform.h
            };

            SDL_SetRenderDrawColor(renderer,
                                   e.sprite.color.r,
                                   e.sprite.color.g,
                                   e.sprite.color.b,255);
            SDL_RenderFillRect(renderer,&rect);
        }

        SDL_RenderPresent(renderer);
    }

    void run() {
        while (running) {
            Uint32 current = SDL_GetTicks();
            float deltaTime = (current - lastTick)/1000.0f;
            lastTick = current;

            input();
            update(deltaTime);
            render();
        }
    }

    void clean() {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
};

int main() {
    Engine engine;
    if (engine.init()) engine.run();
    engine.clean();
    return 0;
}
