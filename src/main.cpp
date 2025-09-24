#include <iostream>
#include <raylib.h>
#include <vector>

Color skyBlue = {200, 209, 250, 255};
Color darkblue = {55,31,72,255};
struct Plat
{
    int x, y, width, height;
};
bool gameOver = false;


enum GameState
{
    PLAYING,
    GAME_OVER,
    GAME_COMPLETE
};

GameState currentState = PLAYING;

class Platform
{
public:
    std::vector<Plat> platformVec = {
        {-20, 400, 300, 3000},
        {280, 340, 90, 3000},

        {390, 280, 70, 3000},
        {460, 410, 170, 3000},
        {580, 360, 50, 3000},
        {640, 400, 120, 3000},

        {780, 260, 160, 3000},
        {940, 300, 150, 3000},
        {1040, 150, 100, 3000},
        {1090, 350, 130, 3000},

        {1220, 230, 170, 3000},
        {1390, 410, 60, 3000},
        {1450, 280, 90, 3000},
        {1540, 430, 160, 3000},

        {1700, 270, 140, 3000},
        {1840, 240, 170, 3000},
        {1950, 290, 50, 3000},
        {2090, 400, 110, 3000},

        {2220, 240, 160, 3000},
        {2380, 440, 40, 3000},
        {2500, 310, 130, 3000},
        {2550, 470, 150, 3000},

        {2700, 380, 120, 3000},
        {2820, 250, 80, 3000},
        {2900, 410, 90, 3000},
        {2990, 280, 160, 3000},

        {3150, 130, 180, 3000},
        {3330, 400, 70, 3000},
        {3400, 660, 40, 3000},
        {3440, 410, 140, 3000},

        {3600, 260, 120, 3000},
        {3720, 400, 80, 3000},
        {3800, 270, 100, 3000},
        {3960, 600, 100, 3000},

        {4090, 400, 180, 3000},
        {4270, 400, 60, 3000},
        {4330, 400, 80, 3000},
        {4410, 0, 50, 3000}};

    void Draw()
    {
        for (auto &p : platformVec)
        {
            DrawRectangle(p.x, p.y, p.width, p.height, BLACK);
        }
    }

    void Update()
    {
        for (unsigned int i = 0; i < platformVec.size(); i++)
        {
            if ((platformVec[platformVec.size() - 1].x) + (platformVec[platformVec.size() - 1].width) > GetScreenWidth())
            {
                platformVec[i].x -= 3;
            }
        }
    }
};

class Runner
{
public:
    float x, y;
    int speed_x;
    float speed_y = 0;
    float gravity = 0.1f;
    int jump_strength = -7;
    int radius;
    bool onPlatform = false;
    Texture2D hero;
    std::vector<Texture2D> runningHero;
    int frameCount = 10;
    int currentFrame = 0;
    float frameTime = 0.1f;
    float frameCounter = 0.0f;

    Runner()
    {
        Image img = LoadImage("Graphics/Idle__000.png");
        float aspect = (float)img.width / (float)img.height;
        int newHeight = 50;
        int newWidth = (int)(aspect * newHeight);
        ImageResize(&img, newWidth, newHeight);
        hero = LoadTextureFromImage(img);
        UnloadImage(img);

        for (int i = 0; i < frameCount; i++){
            std::string path = "Graphics/Run__00" + std::to_string(i) + ".png";
            Image runningImg = LoadImage(path.c_str());

            float aspect = (float)runningImg.width / (float)runningImg.height;
            int newHeight = 50;
            int newWidth = (int)(aspect * newHeight);
            ImageResize(&runningImg, newWidth, newHeight);
            runningHero.push_back(LoadTextureFromImage(runningImg));
            UnloadImage(runningImg);
        }
            
    }

    void Draw()
    {
        if (speed_x > 0){
            DrawTexture(runningHero[currentFrame], x, y, BLACK);
        }
        else{
            DrawTexture(hero, x, y, BLACK);
        }
    }

    ~Runner()
    {
        UnloadTexture(hero);
        for (auto &tex : runningHero)
        {
            UnloadTexture(tex);
        }
    }

    void Update(std::vector<Plat> &platformVec, float deltaTime)
    {
        x += speed_x;
        speed_y += gravity;
        y += speed_y;
        onPlatform = false;

        if (speed_x > 0)
        {
            frameCounter += deltaTime;
            if (frameCounter >= frameTime)
            {
                frameCounter = 0.0f;
                currentFrame++;
                if (currentFrame >= frameCount)
                    currentFrame = 0;
            }
        }

        if (CheckCollisionWithPlatform(platformVec))
        {
            speed_y = 0;
            onPlatform = true;
        }

        if (CheckHorizontalCollision(platformVec))
        {
            speed_x = 0;
        }
        else
        {
            speed_x = 2;
        }

        if (onPlatform && IsKeyPressed(KEY_SPACE))
        {
            speed_y = jump_strength;
            onPlatform = false;
        }
    }

    bool CheckCollisionWithPlatform(std::vector<Plat> &platform)
    {
        if(speed_x > 0){
            for(auto &p: platform){
                if((x + runningHero[currentFrame].width) > p.x && x < (p.x + p.width)){
                    if((y + runningHero[currentFrame].height >= p.y)){
                        y = p.y - runningHero[currentFrame].height;
                        speed_y = 0;
                        return true;
                    }
                }
            }
            return false;
        }else{
            for (auto &p : platform){
                if ((x + hero.width) > p.x && (x) < (p.x + p.width)){
                    if ((y + hero.height) >= p.y){
                        y = p.y - hero.height;
                        speed_y = 0;
                        return true;
                    }
                }
            }
            return false;
        }
    }

    bool CheckHorizontalCollision(std::vector<Plat> &platform)
    {
        if(speed_x > 0){
            for(auto &p : platform){
                if((y + runningHero[currentFrame].height) >= p.y && (y - runningHero[currentFrame].height) < (p.y + p.height)){
                    if((x + runningHero[currentFrame].height) >= p.x && x < p.x){
                        x = p.x - hero.width;
                        speed_x = 0;
                        return true;
                    }
                }
            }
            return false;
        }else{
            for (auto &p : platform){
            if ((y + hero.height) >= p.y && (y - hero.height) < (p.y + p.height)){
                if ((x + hero.width) >= p.x && x < p.x){
                    x = p.x - hero.width;
                    speed_x = 0;
                    return true;
                }
            }
        }
        return false;
        }
    }
};

class Flag
{
public:
    float x = 4194, y = 200, width = 5, height = 200;
    void Draw()
    {
        DrawRectangle(x, y, width, height, BLACK);
        DrawTriangle({4200, 240}, {4240, 240}, {4200, 200}, RED);
    }
};

class Background{
    public:
        Texture2D bg2;
        Texture2D bg3;
        Texture2D bg4;
        Texture2D bg5;
        float scrollx;
        float speed;

        Background(){
            bg2 = LoadTexture("Graphics/BG/2.png");
            bg3 = LoadTexture("Graphics/BG/3.png");
            bg4 = LoadTexture("Graphics/BG/4.png");
            bg5 = LoadTexture("Graphics/BG/5(1).png");
        }

        void Draw(float cameraX){
            float bg2X = -cameraX*0.03;
            float bg3X = -cameraX*0.05;
            float bg4X = -cameraX*0.1;
            float bg5X = -cameraX*0.2;

            for(int i = 0; i<10; i++){
                DrawTextureEx(bg2, {bg2X + i * bg2.width*2, -200}, 0, 2, WHITE);
                DrawTextureEx(bg3, {bg3X + i * bg3.width*2, -200}, 0, 2, WHITE);
                DrawTextureEx(bg4, {bg4X + i * bg4.width*2, -200}, 0, 2, WHITE);
                DrawTextureEx(bg5, {bg5X + i * bg5.width*2, -200}, 0, 2, WHITE);
            }
            DrawRectangle(0, 400, 4400, 3000, darkblue);
        }


        ~Background(){
            UnloadTexture(bg2);
        }
};

class Game
{
public:
    Flag flag;
    Platform platform;
    Runner runner;
    Background background;
    
    void Draw(float deltaTime, float cameraX)
    {
        background.Draw(cameraX);
        platform.Draw();
        runner.Draw();
        flag.Draw();
        runner.Update(platform.platformVec, deltaTime);
    }

    void ResetGame()
    {
        runner.x = 20;
        runner.y = 100;
        runner.speed_x = 2;
        runner.jump_strength = -7;
        currentState = PLAYING;
    }

    void FreezeGame()
    {
        if (currentState == GAME_OVER)
        {
            runner.speed_x = 0;
            runner.speed_y = 0;
        }
        else if (currentState == GAME_COMPLETE)
        {
            runner.jump_strength = 0;
        }
    }
};

int main()
{
    InitWindow(1000, 700, "chaser");
    SetTargetFPS(60);
    

    Game game;

    game.runner.x = 20;
    game.runner.y = 100;
    game.runner.radius = 20;
    game.runner.speed_x = 2;

    Camera2D camera = {0};
    camera.offset = (Vector2){500, 350};
    camera.zoom = 1.0f;

    while (WindowShouldClose() == false)
    {
        float screenCenter = GetScreenWidth() / 2;

        if (game.runner.y > camera.offset.y + 1000)
        {
            currentState = GAME_OVER;
        }

        if (game.runner.x >= game.flag.x)
        {
            currentState = GAME_COMPLETE;
        }

        if (game.runner.x < (game.platform.platformVec.front().x + screenCenter))
        {
            camera.target.x = game.platform.platformVec.front().x + screenCenter;
        }
        else if (game.runner.x > ((game.platform.platformVec.back().x + game.platform.platformVec.back().width) - screenCenter))
        {
            camera.target.x = (game.platform.platformVec.back().x + game.platform.platformVec.back().width) - screenCenter;
        }
        else
        {
            camera.target.x = game.runner.x;
        }

        camera.target.y = game.runner.y;

        BeginDrawing();
        ClearBackground(skyBlue);
        BeginMode2D(camera);

        float dt = GetFrameTime();
        game.Draw(dt, camera.target.x);

        EndMode2D();

        if (currentState == GAME_COMPLETE)
        {
            game.FreezeGame();
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));
            DrawText("LEVEL COMPLETE", GetScreenWidth() / 2 - 200, GetScreenHeight() / 2 - 50, 40, YELLOW);
            DrawText("Press ENTER to restart", GetScreenWidth() / 2 - 150, GetScreenHeight() / 2 + 20, 20, WHITE);

            if (IsKeyPressed(KEY_ENTER))
            {
                game.ResetGame();
            }
        }
        else if (currentState == GAME_OVER)
        {
            game.FreezeGame();
            DrawText("GAME OVER!!!", GetScreenWidth() / 2 - 150, GetScreenHeight() / 2 - 50, 40, RED);
            DrawText("Press ENTER to restart", GetScreenWidth() / 2 - 150, GetScreenHeight() / 2 + 20, 20, WHITE);

            if (IsKeyPressed(KEY_ENTER))
            {
                game.ResetGame();
            }
        }
        EndDrawing();
    }
    CloseWindow();

    return 0;
}