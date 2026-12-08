#include <raylib.h>

class Car
{
public:
    Car()
    {
        image = LoadTexture("car.png");
        position.x = 400;
        position.y = 400;
    }
    ~Car()
    {
        UnloadTexture(image);
    }
    void Draw()
    {
        DrawTextureEx(image, position, 0.0f, 0.2f, WHITE);
    }
    void update()
    {
        if (IsKeyDown(KEY_LEFT) && position.x > 130)
        {

            position.x -= 3;
        }

        if (IsKeyDown(KEY_RIGHT) && position.x < 610)
        {
            position.x += 3;
        }
        if (IsKeyDown(KEY_UP) && position.y>0)
        {
            position.y -= 3;
        }

        if (IsKeyDown(KEY_DOWN) &&  position.y<(GetScreenHeight() - 150))
        {
            position.y += 3;
        }
    }

private:
    Texture2D image;
    Vector2 position;
};

int main()
{

    InitWindow(800, 800, "My First raylib Game");
    SetTargetFPS(60);

    Texture2D background = LoadTexture("road2.png");
    float scrollY = 0.0f;
    float scrollSpeed = 150.0f;

    if (background.width == 0)
        TraceLog(LOG_ERROR, "Background failed to load!");

    Car P1;
    // Game Loop
    while (WindowShouldClose() == false)
    {
        // 1. Event Handling

        // 2. Updating Positions
        P1.update();
        scrollY -= scrollSpeed * GetFrameTime();

        if (scrollY <= -background.height)
        {
            scrollY = 0.0f;
        }

        // 3. Drawing
        BeginDrawing();

        // Draw the first road (scrolling out of view)
        DrawTextureEx(background, {0, scrollY }, 0.0f, 1.0f, WHITE);
        // Draw the second road, positioned directly below the first
        DrawTextureEx(background, {0, scrollY + background.height }, 0.0f, 1.0f, WHITE);
        P1.Draw();

        EndDrawing();
    }

    UnloadTexture(background);

    CloseWindow();
    return 0;
}