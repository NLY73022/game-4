#include "raylib.h"

int main()
{
    // Screen dimensions
    int SW = 1200;
    int SH = 800;
    InitWindow(SW, SH, "My first Game");

    // Load the spritesheet texture
    Texture2D s;
    s = LoadTexture("textures/scarfy.png");

    // Define the source rectangle for one frame of the spritesheet
    Rectangle rec;
    rec.width = s.width / 6;   // 6 frames in the spritesheet
    rec.height = s.height;
    rec.x = 0;                  // Start at the first frame
    rec.y = 0;

    // Starting position of the character (centered horizontally, on the ground)
    Vector2 pos;
    pos.x = SW / 2;
    pos.y = SH - s.height;

    // Physics / movement variables
    float velocity = 0.0f;          // Current vertical velocity (pixels per second)
    const float gravity = 1000.0f;  // Gravity pulling character down (pixels/sec²)
    const float jumpForce = -600.0f;// Upward force when jumping (negative = up)

    // Ground level: the Y position where the character stands
    float groundY = SH - s.height;

    // Animation variables
    int frame = 0;                  // Current animation frame (0–5)
    float frameTimer = 0.0f;        // Timer to track when to switch frames
    const float frameSpeed = 0.1f;  // Seconds per frame

    bool isOnGround = true;         // Tracks whether the character is on the ground

    SetTargetFPS(60);

    while (WindowShouldClose() == false)
    {
        // --- UPDATE ---

        // Get time elapsed since last frame (for frame-rate-independent movement)
        const float dt = GetFrameTime();

        // Apply gravity every frame to pull the character down
        velocity += gravity * dt;

        // Move the character vertically based on current velocity
        pos.y += velocity * dt;

        // Prevent the character from falling below the ground
        if (pos.y >= groundY)
        {
            pos.y = groundY;        // Snap to ground
            velocity = 0.0f;        // Stop vertical movement
            isOnGround = true;      // Character has landed
        }

        // Jump when SPACE is pressed and character is on the ground
        if (IsKeyPressed(KEY_SPACE) && isOnGround)
        {
            velocity = jumpForce;   // Launch upward
            isOnGround = false;     // Character is now in the air
        }

        // --- ANIMATION ---
        // Only animate when the character is on the ground (walking cycle)
        if (isOnGround)
        {
            frameTimer += dt;           // Accumulate time
            if (frameTimer >= frameSpeed)
            {
                frameTimer = 0.0f;      // Reset timer
                frame++;                // Advance to next frame
                if (frame >= 6) frame = 0; // Loop back to first frame after 6
            }
        }
        else
        {
            frame = 0; // freeze on first frame while in the air
        }

        // Update the source rectangle to show the correct animation frame
        rec.x = frame * rec.width;

        // --- DRAW ---
        BeginDrawing();
        ClearBackground(BLACK);

        // Draw the current frame of the character at its position
        DrawTextureRec(s, rec, pos, WHITE);

        EndDrawing();
    }

    // Unload texture from memory before closing
    UnloadTexture(s);
    CloseWindow();
}
