#include "raylib.h"
#include <vector>
#include <string>
#include <algorithm>

struct TreeNode {
    std::string song_name;
    std::string artist_name;
    std::string filename;
    TreeNode* left;
    TreeNode* right;
    int height;
    TreeNode(std::string name, std::string arname, std::string fn) {
        this->song_name = name;
        this->artist_name = arname;
        this->filename = fn;
        this->left = nullptr;
        this->right = nullptr;
        this->height = 1;
    }
};

class avlbst {
private:
    TreeNode* head = nullptr;

    // Get height of a node (0 for null)
    int height(TreeNode* node) {
        if (!node) {
            return 0;
        }
        return node->height;
    }

    // Update height of a node
    void updateHeight(TreeNode* node) {
        if (node) {
            node->height = 1 + std::max(height(node->left), height(node->right));
        }
    }

    // Get balance factor of a node
    int getBalance(TreeNode* node) {
        if (!node) {
            return 0;
        }
        return height(node->left) - height(node->right);
    }

    // Left rotation
    TreeNode* leftrotate(TreeNode* y) {
        TreeNode* x = y->right;
        TreeNode* t = x->left;
        x->left = y;
        y->right = t;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // Right rotation
    TreeNode* rightrotate(TreeNode* y) {
        TreeNode* x = y->left;
        TreeNode* t = x->right;
        x->right = y;
        y->left = t;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // Fix (balance) the tree at node
    TreeNode* fix(TreeNode* node) {
        if (!node) return node;

        updateHeight(node);
        int balance = getBalance(node);

        // Left-Left (LL) case
        if (balance > 1 && getBalance(node->left) >= 0) {
            return rightrotate(node);
        }
        // Left-Right (LR) case
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftrotate(node->left);
            return rightrotate(node);
        }
        // Right-Right (RR) case
        if (balance < -1 && getBalance(node->right) <= 0) {
            return leftrotate(node);
        }
        // Right-Left (RL) case
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightrotate(node->right);
            return leftrotate(node);
        }
        return node;
    }

    // Recursive insert function
    TreeNode* insertNode(TreeNode* node, std::string name, std::string arname, std::string fname) {
        if (!node) {
            return new TreeNode(name, arname, fname);
        }
        if (name < node->song_name) {
            node->left = insertNode(node->left, name, arname, fname);
        }
        else if (name > node->song_name) {
            node->right = insertNode(node->right, name, arname, fname);
        }
        else {
            
            node->artist_name = arname;
            node->filename = fname;
            return node;
        }
        return fix(node);
    }

    
    void searchNodes(TreeNode* node, const std::string& filter, std::vector<TreeNode*>& results) {
        if (!node) return;
        searchNodes(node->left, filter, results);
        std::string lowerName = node->song_name;
        std::string lowerFilter = filter;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
        std::transform(lowerFilter.begin(), lowerFilter.end(), lowerFilter.begin(), ::tolower);
        if (filter.empty() || lowerName.find(lowerFilter) != std::string::npos) {
            results.push_back(node);
        }
        searchNodes(node->right, filter, results);
    }

public:
    // Insert from vector of vectors
    void insert(std::vector<std::vector<std::string>>& v) {
        for (int i = 0; i < v.size(); i++) {
            if (v[i].size() >= 3) {
                head = insertNode(head, v[i][0], v[i][1], v[i][2]);
            }
        }
    }

    // Search function to find matching songs
    std::vector<TreeNode*> search(const std::string& filter) {
        std::vector<TreeNode*> results;
        searchNodes(head, filter, results);
        return results;
    }
};

struct SongButton {
    Rectangle bounds;
    TreeNode* tn;
    Music music;
    bool hovered = false;
    bool playing = false;
    bool paused = false;
};

class SpotifyClone {
private:
    avlbst tree;
public:
    std::vector<SongButton> songs;
    std::string input;
    Rectangle inputBox;
    bool mouseOnText = false;
    int framesCounter = 0;
    int index = -1;
    float scrollY = 0;
    const float itemHeight = 60;
    std::vector<int> visibleIndices;
    bool draggingScrollbar = false;
    float dragOffsetY = 0;
    float scrollbarY = 150;
    float scrollbarHeight = 60;
    float scrollbarX = 770;   // near right edge
    float scrollbarWidth = 10;


    SpotifyClone() {
        inputBox = { 250, 40, 300, 50 };
        InitSongs();
    }

    ~SpotifyClone() {
        for (auto& s : songs) UnloadMusicStream(s.music);
    }

    void InitSongs() {
        std::vector<std::vector<std::string>> songData = {
            {"Blinding_Lights", "THE WEEKND", "resources/Blinding-Lights.mp3"},
            {"Kaho Na Kaho", "Amir_Jamal", "resources/Kaho-Na-Kaho.mp3"},
            {"Fein", "Travis_Scott", "resources/Fein.mp3"},
            {"Winning_Speech", "KARAN AUJLA", "resources/Winning-Speech.mp3"},
            {"20min", "LIL UZI VERT", "resources/20min.mp3"},
            {"Bewafa", "Imran Khan", "resources/Bewafa.mp3"},
            {"Hangover", "Salman Khan", "resources/Hangover.mp3"},
            {"Pretty_Little_Baby", "Travis Scott", "resources/Pretty-Little-Baby.mp3"}
        };
        tree.insert(songData);
        auto nodes = tree.search(""); 
        float x = 250;
        float y = 150;
        for (auto* node : nodes) {
            SongButton sb;
            sb.bounds = { x, y, 300, 40 };
            sb.tn = node;
            sb.music = LoadMusicStream(node->filename.c_str());
            songs.push_back(sb);
            y += itemHeight;
        }
    }

    bool filterSongs(const std::string& filter, TreeNode* node) {
        if (!node) return false;
        std::string lowerName = node->song_name;
        std::string lowerFilter = filter;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
        std::transform(lowerFilter.begin(), lowerFilter.end(), lowerFilter.begin(), ::tolower);
        return filter.empty() || lowerName.find(lowerFilter) != std::string::npos;
    }

    void Update() {
        Vector2 mouse = GetMousePosition();
        mouseOnText = CheckCollisionPointRec(mouse, inputBox);
        SetMouseCursor(mouseOnText ? MOUSE_CURSOR_IBEAM : MOUSE_CURSOR_DEFAULT);

        bool hoverPause = CheckCollisionPointRec(mouse, { 580, 40, 80, 40 });
        bool hoverSkip = CheckCollisionPointRec(mouse, { 680, 40, 80, 40 });

        
        if (hoverPause && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            if (index >= 0 && index < static_cast<int>(songs.size())) {
                if (songs[index].playing) {
                    PauseMusicStream(songs[index].music);
                    songs[index].playing = false;
                    songs[index].paused = true;
                }
                else {
                    ResumeMusicStream(songs[index].music);
                    songs[index].playing = true;
                    songs[index].paused = false;
                }
            }
        }

        // SKIP BUTTON
        if (hoverSkip && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            if (!songs.empty()) {
                if (index >= 0 && index < static_cast<int>(songs.size())) {
                    StopMusicStream(songs[index].music);
                    songs[index].playing = false;
                }
                index = (index + 1) % songs.size();
                PlayMusicStream(songs[index].music);
                songs[index].playing = true;
                songs[index].paused = false;
            }
        }

        // TEXT INPUT
        if (mouseOnText) {
            int key = GetCharPressed();
            while (key > 0) {
                if ((key >= 32) && (key <= 125) && input.size() < 20) {
                    input += static_cast<char>(key);
                }
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !input.empty()) input.pop_back();
            framesCounter++;
        }
        else {
            framesCounter = 0;
        }

        // SCROLLING
        float wheel = GetMouseWheelMove();
        scrollY -= wheel * itemHeight;

        // Determine visible songs based on AVL search
        visibleIndices.clear();
        auto filteredNodes = tree.search(input);
        for (int i = 0; i < songs.size(); i++) {
            if (std::find(filteredNodes.begin(), filteredNodes.end(), songs[i].tn) != filteredNodes.end())
                visibleIndices.push_back(i);
        }

        // Clamp scrolling
        float windowHeight = 450.0f;
        float topOffset = 150.0f;
        float maxScroll = std::max(0.0f, static_cast<float>(visibleIndices.size()) * itemHeight - (windowHeight - topOffset));
        if (scrollY < 0) scrollY = 0;
        if (scrollY > maxScroll) scrollY = maxScroll;
       
        Vector2 mouse2 = GetMousePosition();
        Rectangle scrollbarRect = { scrollbarX, scrollbarY, scrollbarWidth, scrollbarHeight };

        // Start dragging if user clicks on the bar
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse2, scrollbarRect)) {
            draggingScrollbar = true;
            dragOffsetY = mouse2.y - scrollbarY;
        }

        // Stop dragging
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            draggingScrollbar = false;
        }

        // If dragging, update scrollY directly based on mouse position
        if (draggingScrollbar) {
            float newY = mouse2.y - dragOffsetY;

            // Clamp scrollbar movement (between list area, 150–450)
            if (newY < 150) newY = 150;
            if (newY > 450 - scrollbarHeight) newY = 450 - scrollbarHeight;
            scrollbarY = newY; 

            // Convert scrollbar position into scrollY (so it moves songs)
            float visibleArea = 300.0f; // height of list display area
            float totalScrollable = std::max(0.0f, static_cast<float>(visibleIndices.size()) * itemHeight - visibleArea);
            if (totalScrollable > 0)
                scrollY = ((scrollbarY - 150) / (visibleArea - scrollbarHeight)) * totalScrollable;
            else
                scrollY = 0;
        }
        // Sync scrollbarY with scrollY when using mouse wheel
        float visibleArea = 300.0f;
        float totalScrollable = std::max(0.0f, static_cast<float>(visibleIndices.size()) * itemHeight - visibleArea);
        if (totalScrollable > 0)
            scrollbarY = 150 + (scrollY / totalScrollable) * (visibleArea - scrollbarHeight);
        else
            scrollbarY = 150;



        // Update song positions and check hover/play clicks
        for (int v = 0; v < visibleIndices.size(); v++) {
            int i = visibleIndices[v];
            songs[i].bounds.y = topOffset + v * itemHeight - scrollY;
            songs[i].hovered = CheckCollisionPointRec(mouse, songs[i].bounds);

            if (songs[i].hovered && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
                // Stop currently playing
                if (index >= 0 && index < static_cast<int>(songs.size())) {
                    StopMusicStream(songs[index].music);
                    songs[index].playing = false;
                }
                PlayMusicStream(songs[i].music);
                songs[i].playing = true;
                songs[i].paused = false;
                index = i;
            }

            // Update currently playing stream
            if (songs[i].playing) UpdateMusicStream(songs[i].music);
        }
    }

    void Draw() {
        DrawRectangle(scrollbarX, 150, scrollbarWidth, 300, GRAY); // background track
        DrawRectangle(scrollbarX, scrollbarY, scrollbarWidth, scrollbarHeight, draggingScrollbar ? DARKGRAY : RAYWHITE);

        Vector2 mouse = GetMousePosition();
        DrawRectangle(580, 40, 80, 40, DARKGRAY);
        DrawRectangle(680, 40, 80, 40, DARKGRAY);
        bool hoverPause = CheckCollisionPointRec(mouse, { 580, 40, 80, 40 });
        bool hoverSkip = CheckCollisionPointRec(mouse, { 680, 40, 80, 40 });
        DrawText("Pause", 595, 50, 20, (index >= 0 && songs[index].paused ? SKYBLUE : (hoverPause ? SKYBLUE : RAYWHITE)));
        DrawText("Skip", 705, 50, 20, hoverSkip ? SKYBLUE : RAYWHITE);

        DrawRectangleRec(inputBox, LIGHTGRAY);
        DrawRectangleLines(inputBox.x, inputBox.y, inputBox.width, inputBox.height, mouseOnText ? RED : DARKGRAY);
        DrawText(input.c_str(), inputBox.x + 8, inputBox.y + 12, 30, MAROON);
        if (mouseOnText && input.size() < 20) {
            if ((framesCounter / 20) % 2 == 0)
                DrawText("_", inputBox.x + 10 + MeasureText(input.c_str(), 30), inputBox.y + 12, 30, MAROON);
        }

        // SONG LIST
        int visibleIndex = 0;
        for (int idx : visibleIndices) {
            auto& s = songs[idx];
            if (s.bounds.y + s.bounds.height < 150 || s.bounds.y > 450)
            continue;

            Color bgColor = s.playing ? Color{ 230, 255, 230, 255 } : RAYWHITE;
            Color textColor = s.hovered ? BEIGE : DARKGRAY;

            DrawRectangleRounded(s.bounds, 0.3f, 10, bgColor);
            DrawText(s.tn->song_name.c_str(), s.bounds.x + 10, s.bounds.y + 5, 20, textColor);
            DrawText(s.tn->artist_name.c_str(), s.bounds.x + 10, s.bounds.y + 25, 15, textColor);

            if (s.playing)
                DrawText("PLAYING..", s.bounds.x + 200, s.bounds.y + 10, 20, GREEN);

            visibleIndex++;
        }

        if (visibleIndex == 0)
            DrawText("No songs match your search!", 260, 200, 20, GRAY);
    }
};

int main() {
    InitWindow(800, 450, "Raylib Spotify Clone - Scrollable");
    InitAudioDevice();
    SetTargetFPS(60);

    Texture2D background = LoadTexture("resources/cyberpunk_street_background.png");
    Texture2D midground = LoadTexture("resources/cyberpunk_street_midground.png");
    Texture2D foreground = LoadTexture("resources/cyberpunk_street_foreground.png");

    float scrollingBack = 0.0f;
    float scrollingMid = 0.0f;
    float scrollingFore = 0.0f;

    SpotifyClone app;

    while (!WindowShouldClose()) {
        // Update background positions
        scrollingBack -= 0.1f;
        scrollingMid -= 0.5f;
        scrollingFore -= 1.0f;

        if (scrollingBack <= -background.width * 2) scrollingBack = 0;
        if (scrollingMid <= -midground.width * 2) scrollingMid = 0;
        if (scrollingFore <= -foreground.width * 2) scrollingFore = 0;

        app.Update();

        BeginDrawing();
        ClearBackground(GetColor(0x052c46ff));

        
        DrawTextureEx(background, { scrollingBack, 20 }, 0.0f, 2.0f, WHITE);
        DrawTextureEx(background, { background.width * 2 + scrollingBack, 20 }, 0.0f, 2.0f, WHITE);

        DrawTextureEx(midground, { scrollingMid, 20 }, 0.0f, 2.0f, WHITE);
        DrawTextureEx(midground, { midground.width * 2 + scrollingMid, 20 }, 0.0f, 2.0f, WHITE);

        DrawTextureEx(foreground, { scrollingFore, 70 }, 0.0f, 2.0f, WHITE);
        DrawTextureEx(foreground, { foreground.width * 2 + scrollingFore, 70 }, 0.0f, 2.0f, WHITE);

        app.Draw();

        EndDrawing();
    }

    UnloadTexture(background);
    UnloadTexture(midground);
    UnloadTexture(foreground);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}