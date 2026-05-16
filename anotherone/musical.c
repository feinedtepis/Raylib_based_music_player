#include "raylib.h"
#include <string.h>

#define NUM_SONGS 3
#define MAX_INPUT_CHARS 20


typedef struct {
    Rectangle bounds;
    const char* name;
    Music music;
    bool hovered;
    bool playing;
} SongButton;

void filtersongs(char* name, char* filter);
void InitSongs(SongButton songs[]);
void UpdateSongs(SongButton songs[], const char* filter);
void DrawSongs(SongButton songs[], const char* filter);
void UnloadSongs(SongButton songs[]);
void UpdateInputBox(char* input, int* letterCount, Rectangle box, bool* mouseOnText, int* framesCounter);
void DrawInputBox(char* input, int letterCount, Rectangle box, bool mouseOnText, int framesCounter);

// --- MAIN ---
int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 500;

    InitWindow(screenWidth, screenHeight, "🎧 Raylib Spotify Clone - Search Songs");
    InitAudioDevice();

    // --- Input Box ---
    char input[MAX_INPUT_CHARS + 1] = "\0";
    int letterCount = 0;
    Rectangle inputBox = { screenWidth / 2.0f - 150, 40, 300, 50 };
    bool mouseOnText = false;
    int framesCounter = 0;

    // --- Songs ---
    SongButton songs[NUM_SONGS] = { 0 };
    InitSongs(songs);

    SetTargetFPS(60);

    // --- Main Loop ---
    while (!WindowShouldClose()) {
        UpdateInputBox(input, &letterCount, inputBox, &mouseOnText, &framesCounter);
        UpdateSongs(songs, input);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Type a song name to filter:", 220, 10, 20, DARKGRAY);
        DrawInputBox(input, letterCount, inputBox, mouseOnText, framesCounter);
        DrawSongs(songs, input);

        EndDrawing();
    }

    UnloadSongs(songs);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

#include <ctype.h>
#include <string.h>


int filterSongs(const char* name, const char* filter) {
    if (strlen(filter) == 0) return 1; 

    int nameLen = strlen(name);
    int filterLen = strlen(filter);

    for (int i = 0; i <= nameLen - filterLen; i++) {
        int match = 1;
        for (int j = 0; j < filterLen; j++) {
            if (tolower(name[i + j]) != tolower(filter[j])) {
                match = 0;
                break;
            }
        }
        if (match) return 1; 
    }

    return 0; 
}

void InitSongs(SongButton songs[]) {
    const char* names[NUM_SONGS] = { "Dreams", "Ocean Waves", "City Lights" };
    const char* files[NUM_SONGS] = {
        "resources/song1.mp3",
        "resources/song2.mp3",
        "resources/song3.mp3"
    };

    for (int i = 0; i < NUM_SONGS; i++) {
        songs[i].name = names[i];
        songs[i].music = LoadMusicStream(files[i]);
        songs[i].hovered = false;
        songs[i].playing = false;

        songs[i].bounds = (Rectangle){ 250, 150 + i * 60, 300, 40 };
    }
}

void UpdateSongs(SongButton songs[], const char* filter) {
    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < NUM_SONGS; i++) {
        SongButton* s = &songs[i];

        bool visible = (strlen(filter) == 0) || (filterSongs(s->name, filter) != 0);
        if (!visible) continue;

        s->hovered = CheckCollisionPointRec(mouse, s->bounds);

        if (s->hovered && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
           
            for (int j = 0; j < NUM_SONGS; j++) {
                if (songs[j].playing) {
                    StopMusicStream(songs[j].music);
                    songs[j].playing = false;
                }
            }

         
            PlayMusicStream(s->music);
            s->playing = true;
        }

        if (s->playing) UpdateMusicStream(s->music);
    }
}

void DrawSongs(SongButton songs[], const char* filter) {
    int visibleIndex = 0;
    for (int i = 0; i < NUM_SONGS; i++) {
        SongButton* s = &songs[i];
        bool visible = (strlen(filter) == 0) || (filterSongs(s->name, filter) != 0);
        if (!visible) continue;

        
        float y = 150 + visibleIndex * 60;
        s->bounds.y = y;

        Color textColor = s->hovered ? GREEN : DARKGRAY;
        Color bgColor = s->playing ? (Color) { 230, 255, 230, 255 } : RAYWHITE;

        DrawRectangleRounded(s->bounds, 0.3f, 10, bgColor);
        DrawText(s->name, (int)s->bounds.x + 10, (int)s->bounds.y + 10, 20, textColor);

        if (s->playing) DrawText("▶", (int)s->bounds.x - 30, (int)s->bounds.y + 8, 25, GREEN);

        visibleIndex++;
    }

    if (visibleIndex == 0)
        DrawText("No songs match your search!", 260, 200, 20, GRAY);
}

void UnloadSongs(SongButton songs[]) {
    for (int i = 0; i < NUM_SONGS; i++) {
        UnloadMusicStream(songs[i].music);
    }
}

void UpdateInputBox(char* input, int* letterCount, Rectangle box, bool* mouseOnText, int* framesCounter) {
    *mouseOnText = CheckCollisionPointRec(GetMousePosition(), box);
    if (*mouseOnText) SetMouseCursor(MOUSE_CURSOR_IBEAM);
    else SetMouseCursor(MOUSE_CURSOR_DEFAULT);

    if (*mouseOnText) {
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125) && (*letterCount < MAX_INPUT_CHARS)) {
                input[*letterCount] = (char)key;
                input[*letterCount + 1] = '\0';
                (*letterCount)++;
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE)) {
            (*letterCount)--;
            if (*letterCount < 0) *letterCount = 0;
            input[*letterCount] = '\0';
        }

        (*framesCounter)++;
    }
    else {
        *framesCounter = 0;
    }
}

void DrawInputBox(char* input, int letterCount, Rectangle box, bool mouseOnText, int framesCounter) {
    DrawRectangleRec(box, LIGHTGRAY);
    DrawRectangleLines((int)box.x, (int)box.y, (int)box.width, (int)box.height,
        mouseOnText ? RED : DARKGRAY);

    DrawText(input, (int)box.x + 8, (int)box.y + 12, 30, MAROON);

    if (mouseOnText && (letterCount < MAX_INPUT_CHARS)) {
        if (((framesCounter / 20) % 2) == 0)
            DrawText("_", (int)box.x + 10 + MeasureText(input, 30), (int)box.y + 12, 30, MAROON);
    }
}
