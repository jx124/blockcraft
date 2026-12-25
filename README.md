# Quick start

## Local development on Fedora

1. Install the development dependencies.

   ```bash
   sudo dnf install git gcc gcc-c++ cmake make pkgconf-pkg-config \
     zeromq-devel cppzmq-devel libglvnd-devel python3 python3-jinja2 \
     wayland-devel libxkbcommon-devel \
     libX11-devel libXrandr-devel libXinerama-devel libXcursor-devel libXi-devel libXext-devel
   ```

2. Initialize the GLAD submodule and build.

   ```bash
   git submodule update --init --recursive
   ./build.sh
   ```

3. Run `./build/server/game_server` and `./build/client/game_client` in separate terminals.

CMake downloads and builds GLFW and downloads GLM on the first client configure. The GLFW build enables both Wayland and X11 by default on Fedora. For an X11-only build, omit `wayland-devel` and `libxkbcommon-devel` and run `./build.sh -DGLFW_BUILD_WAYLAND=OFF`. GLAD uses Python and Jinja2 to generate the OpenGL loader during the build.

## Settings and shortcuts

Run both executables from the project root. All keys are required. Lines starting with `#` are comments.

- [settings.cfg](settings.cfg) holds simulation timing, network endpoints, initial window and spawn settings, and server generation settings. Restart the affected process after editing. Keep simulation timing consistent across machines.
- [runtime.cfg](runtime.cfg) holds client camera, sky, movement, debug display, and chunk streaming settings. Save edits and press **F5** to apply them. The client logs the result in the terminal. If validation fails, the previous values stay active.
- Press **F3** to show or hide the debug menu. **Escape** toggles mouse capture.

The default simulation runs at 20 ticks per second (50 ms per tick). A stall contributes at most 0.25 seconds of simulation time. The client interpolates positions between ticks and updates mouse look every frame. Movement is local for now. The server accepts chunk requests between ticks and sends completed chunks on each tick.

Keep `render_radius <= request_radius <= unload_radius`. Larger radii increase memory use and initial load time. Chunk dimensions and world bounds remain shared constants in `shared/include/world/chunk_data.hpp`.

## Docker server deployment

Compose mounts the project settings file read-only. Restart the server after edits. If you change the server port, update the port mapping in `compose.yaml` and the client endpoint too.

```bash
docker compose up
```
