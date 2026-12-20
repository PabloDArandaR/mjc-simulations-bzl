load(":pkg_config.bzl", "pkg_config_repository")

def _impl(_mctx):
    pkg_config_repository(
        name = "system_libs",
        targets = {
            "wayland": "wayland-client wayland-cursor wayland-egl xkbcommon",
            "x11": "x11 xrandr xinerama xcursor xi",
            "opengl": "gl",
        },
        hints = {
            "wayland": "sudo apt install libwayland-dev libxkbcommon-dev wayland-protocols",
            "x11": "sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev",
            "opengl": "sudo apt install libgl-dev",
        },
    )

system_deps = module_extension(implementation = _impl)
