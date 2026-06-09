# 🪐 OpenGL Solar System

An interactive, real-time 3D solar system rendered from scratch in modern **C++ / OpenGL**.
Textured planets orbit a glowing sun under per-fragment Phong lighting, and the scene can be
explored with three switchable camera modes.

> 📸 **Screenshots:** add 2–3 captures of the running scene here (e.g. `docs/orbit.png`,
> `docs/closeup.png`). A short screen-recording GIF of the orbiting planets makes a strong
> first impression — replace this line with it.

## Features

- **Procedurally generated sphere mesh** (`MeshSphere`) built from latitude/longitude
  subdivisions with correct normals and UV coordinates.
- **Texture-mapped celestial bodies** — Sun, Mercury, Venus, Earth, Moon, Mars, Jupiter,
  plus a starfield backdrop, loaded via `stb_image`.
- **Per-fragment Phong shading** (`shaders/phong.vs`, `shaders/phong.fs`) with the sun acting
  as the light source; the sun itself is rendered unlit (emissive).
- **Orbital animation** — each body rotates on its axis and revolves around the sun at its
  own speed/radius, driven by frame-rate-independent `deltaTime`.
- **Three camera modes**, toggled at runtime:
  - `ORBIT` – auto-orbits the whole system,
  - `FREELOOK` – WASD + mouse fly-through,
  - `CLOSEUP` – snaps to and follows an individual planet.

## Tech stack

| Area | Technology |
|------|------------|
| Language | C++17 |
| Graphics API | OpenGL |
| Windowing / input | GLFW |
| GL function loading | GLEW |
| Math | GLM |
| Image loading | stb_image (public domain) |
| Build | Visual Studio (`SolarSystem.vcxproj`) |

## Project structure

```
src/        main.cpp, MeshSphere.cpp, CelestialBody.cpp, Shader.cpp
include/    matching headers + stb_image.h
shaders/    phong.vs, phong.fs
textures/   planet & star textures (2K)
```

## Building & running

This is a Visual Studio project that depends on three libraries not committed here
(to keep the repo lean): **GLEW**, **GLFW**, and **GLM**.

1. Download GLEW 2.1.0, GLFW (64-bit), and GLM.
2. In the project's **Properties → VC++ Directories**, point *Include* and *Library*
   directories at their `include/` and `lib/` folders, and add `glew32.lib; glfw3.lib;
   opengl32.lib` under **Linker → Input**.
3. Copy `glew32.dll` next to the built executable.
4. Build (x64) and run. Make sure the `shaders/` and `textures/` folders sit beside the
   executable (or adjust the relative paths in `main.cpp`).

### Controls

| Key / input | Action |
|-------------|--------|
| `1` / `2` / `3` | Switch camera mode (orbit / free-look / close-up) |
| Mouse | Look around (free-look) |
| `W A S D` | Move (free-look) |
| Scroll | Zoom (field of view) |
| `Esc` | Quit |

## Known limitations / future improvements

- Lighting is a single point source; adding shadow mapping and a bloom pass on the sun
  would improve realism.
- Orbits are circular and not to astronomical scale — elliptical orbits (Kepler) are a
  natural next step.
- Library setup is manual; migrating to CMake + vcpkg would make the build reproducible
  across machines.

## License

Released under the [MIT License](LICENSE). Planet textures are used for educational purposes.
