# CS 1410 Environment Check

You do not write any code here. This repository exists to answer one question:
**is your machine ready for CS 1410?**

CS 1410 uses **two** containers, and you need both:

| | What for | Size |
|---|---|---|
| **1. Plain C++** | every Code-Together and every Lab | ~1-2 GB |
| **2. Game** | Holdfast, the semester game -- raylib and a Linux desktop | ~4 GB |

Verify them in that order. Full step-by-step instructions, including what to
install first, are in the **Lab 0** assignment in Canvas. The short version:

## 1. Plain container

Reopen this folder in the container called **"1. Plain C++"**, then:

```bash
cmake --preset default
cmake --build build
./build/environment-check
```

You want four `[PASS]` lines and `All checks passed!`.

## 2. Game container

Reopen in **"2. Game"** -- this one takes longer the first time, and builds
raylib:

```bash
cmake --preset game
cmake --build build
./build/environment-check
./build/graphics-check
```

Open <http://localhost:6080> **before** running `graphics-check`: that is the
Linux desktop in your browser, and the window needs somewhere to appear.

## Submitting

Screenshot the terminal showing `All checks passed!` from **both** steps and
upload the image(s) to Lab 0 in Canvas. Make sure the `[PASS]` lines and the
architecture line are readable.

If something says `[FAIL]`, the message tells you what to fix. If you are
stuck, bring your laptop -- that is what the first class session is for.
