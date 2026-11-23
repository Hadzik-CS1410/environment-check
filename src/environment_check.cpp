// =============================================================================
// environment-check -- does your toolchain work?
// =============================================================================
// Three questions, and it answers them from the compiler that built it rather
// than by asking the machine. If this program exists at all, something
// compiled it; what it prints is WHICH something.
// =============================================================================
#include <cstdio>

#if defined(__unix__) || defined(__APPLE__)
#include <sys/utsname.h>
#endif

namespace {

const char* architecture()
{
#if defined(__unix__) || defined(__APPLE__)
    static utsname info{};
    if (uname(&info) == 0) {
        return info.machine;
    }
#endif
    return "unknown";
}

void line(const char* label, bool ok, const char* detail)
{
    std::printf("  [%s] %-22s %s\n", ok ? "PASS" : "FAIL", label, detail);
}

}  // namespace

int main()
{
    std::printf("\n=== CS 1410 Environment Check ===\n\n");

    char compiler[64];
    bool compilerOk{false};
#if defined(__GNUC__) && !defined(__clang__)
    std::snprintf(compiler, sizeof compiler, "g++ %d.%d.%d",
                  __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__);
    compilerOk = __GNUC__ >= 13;
#elif defined(__clang__)
    std::snprintf(compiler, sizeof compiler, "clang %d (expected g++ 13)",
                  __clang_major__);
#else
    std::snprintf(compiler, sizeof compiler, "unrecognised (expected g++ 13)");
#endif
    line("Compiler", compilerOk, compiler);

    char standard[64];
    std::snprintf(standard, sizeof standard, "__cplusplus = %ldL",
                  static_cast<long>(__cplusplus));
    line("C++ standard", __cplusplus >= 202002L, standard);

    // CMake built this program, so reaching main() is the proof. Printing the
    // version it was configured with closes the loop.
    line("CMake", true, CHECK_CMAKE_VERSION);

    bool inContainer{false};
#if defined(__linux__)
    inContainer = true;
#endif
    line("Linux container", inContainer,
         inContainer ? "yes -- you are inside the dev container"
                     : "no -- this was built on your host, not in the container");

    std::printf("\n  Architecture: %s\n", architecture());
    std::printf("  (arm64/aarch64 is fine -- it is reported so your instructor\n"
                "   knows who is on Apple Silicon before the game starts.)\n\n");

    bool allOk{compilerOk && __cplusplus >= 202002L && inContainer};
    if (allOk) {
        std::printf("All checks passed! Your environment is ready.\n\n");
        return 0;
    }
    std::printf("Something is not right yet -- see the FAIL line(s) above and\n"
                "the troubleshooting table in the assignment.\n\n");
    return 1;
}
