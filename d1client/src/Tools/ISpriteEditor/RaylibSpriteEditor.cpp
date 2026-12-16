#include "RaylibSpriteSource.h"

#include <raylib.h>

#include <algorithm>
#include <string>
#include <vector>

namespace {

constexpr int sidebarWidth = 330;
constexpr int rowHeight = 26;

std::vector<std::string> FindPacks(const char* directory)
{
    const FilePathList paths = LoadDirectoryFilesEx(directory, ".spk;.ispk;.sspk;.aspk", true);
    std::vector<std::string> result;
    result.reserve(paths.count);
    for (unsigned i = 0; i < paths.count; ++i)
        if (!IsFileExtension(paths.paths[i], ".aspk") ||
            TextIsEqual(TextToLower(GetFileName(paths.paths[i])), "effect.aspk"))
            result.emplace_back(paths.paths[i]);
    UnloadDirectoryFiles(paths);
    std::sort(result.begin(), result.end());
    return result;
}

bool Button(const Rectangle& bounds, const char* label, bool enabled)
{
    const bool hover = enabled && CheckCollisionPointRec(GetMousePosition(), bounds);
    DrawRectangleRec(bounds, hover ? DARKBLUE : DARKGRAY);
    DrawText(label, static_cast<int>(bounds.x) + 10, static_cast<int>(bounds.y) + 7, 18,
        enabled ? RAYWHITE : GRAY);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

}

int main(int argc, char** argv)
{
    const bool openSinglePack = argc > 1 && IsFileExtension(argv[1], ".spk;.ispk;.sspk;.aspk");
    const auto paths = openSinglePack ? std::vector<std::string>{argv[1]} :
        FindPacks(argc > 1 ? argv[1] : "Data/Image");
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1000, 720, "DarkEden Sprite Editor");
    if (!IsWindowReady())
        return 1;
    SetWindowMinSize(720, 420);
    SetTargetFPS(60);

    SpriteSource source;
    Texture2D preview{};
    std::vector<Rgba32::Pixel> pixels;
    int color = 0, zoom = 3;
    int scroll = 0, selected = openSinglePack ? 0 : -1, frame = 0, displayedFrame = -1;
    bool opened = openSinglePack && source.Open(paths.front().c_str());

    while (!WindowShouldClose())
    {
        const int rows = std::max(1, (GetScreenHeight() - 50) / rowHeight);
        const auto mouse = GetMousePosition();
        if (mouse.x < sidebarWidth)
            scroll -= static_cast<int>(GetMouseWheelMove()) * 3;
        scroll = std::max(0, std::min(scroll, static_cast<int>(paths.size()) - rows));

        BeginDrawing();
        ClearBackground(Color{22, 24, 28, 255});
        DrawText("Sprite packs", 14, 13, 22, RAYWHITE);
        if (paths.empty())
            DrawText("No sprite packs found", 14, 50, 18, LIGHTGRAY);
        for (int row = 0; row < rows && scroll + row < static_cast<int>(paths.size()); ++row)
        {
            const int index = scroll + row;
            const Rectangle bounds{0, static_cast<float>(45 + row * rowHeight), sidebarWidth, rowHeight};
            const bool hover = CheckCollisionPointRec(mouse, bounds);
            if (index == selected || hover)
                DrawRectangleRec(bounds, index == selected ? DARKBLUE : DARKGRAY);
            if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && index != selected)
            {
                selected = index;
                opened = source.Open(paths[index].c_str());
                frame = 0;
                color = 0;
                displayedFrame = -1;
            }
            DrawText(GetFileName(paths[index].c_str()), 14, static_cast<int>(bounds.y) + 4, 17, RAYWHITE);
        }

        DrawLine(sidebarWidth, 0, sidebarWidth, GetScreenHeight(), DARKGRAY);
        const int left = sidebarWidth + 16;
        if (selected >= 0)
            DrawText(GetFileName(paths[selected].c_str()), left, 12, 22, RAYWHITE);
        if (!opened)
        {
            DrawText(selected < 0 ? "Select a sprite pack" : "Unable to open this sprite pack", left, 65, 20, LIGHTGRAY);
        }
        else
        {
            if ((Button({static_cast<float>(left), 42, 100, 33}, "Previous", frame > 0) ||
                IsKeyPressed(KEY_LEFT)) && frame > 0)
                --frame;
            if ((Button({static_cast<float>(left + 110), 42, 70, 33}, "Next", frame + 1 < source.Count()) ||
                IsKeyPressed(KEY_RIGHT)) && frame + 1 < source.Count())
                ++frame;
            DrawText(TextFormat("Frame %d / %d", frame, source.Count() - 1), left + 195, 50, 18, RAYWHITE);

            const int change = int(IsKeyPressed(KEY_UP)) - int(IsKeyPressed(KEY_DOWN));
            if (source.Colors() && change)
            {
                color = (color + change + source.Colors()) % source.Colors();
                displayedFrame = -1;
            }
            if (IsKeyPressed(KEY_EQUAL)) zoom = std::min(8, zoom + 1);
            if (IsKeyPressed(KEY_MINUS)) zoom = std::max(1, zoom - 1);
            if (displayedFrame != frame)
            {
                if (IsTextureValid(preview))
                    UnloadTexture(preview);
                preview = {};
                int width = 0, height = 0;
                if (source.Read(frame, width, height, pixels, color))
                {
                    const Image image{pixels.data(), width, height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
                    preview = LoadTextureFromImage(image);
                    SetTextureFilter(preview, TEXTURE_FILTER_POINT);
                }
                displayedFrame = frame;
            }
            if (IsTextureValid(preview))
            {
                const float scale = std::min({float(zoom), (GetScreenWidth() - left - 15.0f) / preview.width,
                    (GetScreenHeight() - 122.0f) / preview.height});
                DrawText(TextFormat("%d x %d   RGBA32   +/- zoom", preview.width, preview.height), left, 87, 16, LIGHTGRAY);
                if (source.Colors())
                    DrawText(TextFormat("Up/Down   Palette %d", color), left + 265, 87, 16, LIGHTGRAY);
                const int w = int(scale * preview.width), h = int(scale * preview.height);
                for (int y = 0; y < h; y += 12)
                    for (int x = 0; x < w; x += 12)
                        DrawRectangle(left + x, 113 + y, std::min(12,w-x), std::min(12,h-y),
                            ((x+y)/12)%2 ? Color{54,58,66,255} : Color{72,76,84,255});
                DrawTextureEx(preview, {static_cast<float>(left), 113}, 0, scale, WHITE);
            }
            else
            {
                DrawText("Empty or unsupported frame", left, 87, 17, LIGHTGRAY);
            }
        }
        EndDrawing();
        // This build uses manual frame control to keep the game's native message pump.
        SwapScreenBuffer();
        PollInputEvents();
        WaitTime(1.0 / 60.0);
    }
    if (IsTextureValid(preview))
        UnloadTexture(preview);
    CloseWindow();
    return 0;
}
