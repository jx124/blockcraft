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

## Docker server deployment

```bash
docker compose up
```
