#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <iostream>
#include <cassert>
#include <cstring>
#include <fstream>
#include <sstream>
#include <cstdint>
#include <unordered_set>
#include <array>
#include <algorithm>
#include <deque>
#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>
#endif

#include "common.cpp"
#include "serialization.cpp"
#include "power.cpp"
#include "update.cpp"
#include "render.cpp"

static World world;
static bool loaded = false;

#ifdef PLATFORM_WEB
extern "C" EMSCRIPTEN_KEEPALIVE void resize_game(int width, int height) {
    width = std::max(width, 320);
    height = std::max(height, 240);
    SetWindowSize(width, height);
}
#endif

static void frame() {
    if (!loaded) return;
    BeginDrawing();
    ClearBackground(BLACK);
    update(world);
    render(world);
    EndDrawing();
}

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 800, "0PLAYER Web");
#ifdef PLATFORM_WEB
    EM_ASM({ if (typeof window.sync0PlayerCanvas === 'function') window.sync0PlayerCanvas(); });
#endif
    SetTargetFPS(60);
    TraceLog(LOG_INFO, "DIAG: before load_from_file");
    if (!world.load_from_file("assets/level.bin", false)) {
        TraceLog(LOG_ERROR, "Failed to load assets/level.bin");
        world.clear_grid({10, 10});
        world.editor.on = true;
    }
    TraceLog(LOG_INFO, "DIAG: after load_from_file");
    world.load_replays_from_file();
    TraceLog(LOG_INFO, "DIAG: after load_replays_from_file");
    world.init_finish();
    TraceLog(LOG_INFO, "DIAG: after init_finish");
    render_init(world);
    TraceLog(LOG_INFO, "DIAG: after render_init");
    loaded = true;
#ifdef PLATFORM_WEB
    EM_ASM({ document.getElementById('loading')?.remove(); });
    emscripten_set_main_loop(frame, 0, 1);
#else
    while (!WindowShouldClose()) frame();
#endif
    return 0;
}
