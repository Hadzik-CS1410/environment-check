// =============================================================================
// graphics-check -- can a window actually open?
// =============================================================================
// The game draws in a window on the Linux desktop in your browser. Headers and
// a compiler are not enough: there has to be a display, and a renderer that
// works without a graphics card. This opens a real window, draws one frame,
// and closes.
//
// Only built in the GAME container (cmake -DGRAPHICS=ON).
// =============================================================================
#include <raylib.h>

#include <cstdio>
#include <cstdlib>

int main()
{
    std::printf("\n=== CS 1410 Graphics Check ===\n\n");

    const char* display{std::getenv("DISPLAY")};
    if (!display || !*display) {
        std::printf("  [FAIL] DISPLAY is not set.\n\n"
                    "  You are probably in the plain container. Reopen this\n"
                    "  folder in the GAME container and try again.\n\n");
        return 1;
    }
    std::printf("  [PASS] DISPLAY                 %s\n", display);

    SetTraceLogLevel(LOG_WARNING);          // raylib's banner is noise here
    InitWindow(480, 270, "CS 1410 environment check");
    if (!IsWindowReady()) {
        std::printf("\n  [FAIL] the window would not open.\n\n"
                    "  Open http://localhost:6080 first -- the desktop has to\n"
                    "  be running before a window has anywhere to appear.\n\n");
        return 1;
    }
    std::printf("  [PASS] Window opened           480x270\n");

    // One frame is enough to prove the whole path works.
    BeginDrawing();
    ClearBackground(Color{104, 148, 74, 255});
    DrawText("CS 1410", 150, 100, 40, RAYWHITE);
    DrawText("environment ready", 140, 150, 20, RAYWHITE);
    EndDrawing();

    std::printf("  [PASS] Drew a frame\n");
    CloseWindow();

    std::printf("\n  Renderer: see the 'Vendor/Renderer' lines if you raise the\n"
                "  log level; llvmpipe means software rendering, which is\n"
                "  correct in a container -- there is no GPU.\n\n");
    std::printf("All checks passed! The game will run on this machine.\n\n");
    return 0;
}
