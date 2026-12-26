# Zombie RTS

| Folder | What it is |
| --- | --- |
| `project/` | The Godot project: scenes, art, settings. Open this one in the editor. |
| `src/` | The game's C++ code. |
| `godot-cpp/` | Godot's official C++ bindings (a git submodule, not our code). |

The rest of the repository is the Godot engine itself.

**Language rule:** game code is C++, because the game needs huge numbers of units on screen.
GDScript is only for things that don't need speed, such as menus and test scripts.

## Build and run

You need Python 3, [SCons](https://scons.org) and a C++ compiler (Xcode Command Line Tools on macOS).

```sh
git submodule update --init game/godot-cpp   # once, from the repository root
scons target=editor                          # builds the engine; slow the first time
cd game
scons                                        # builds the game's C++ code
```

On an Apple silicon Mac, add `vulkan=no` to the engine build if the Vulkan SDK isn't installed
(Metal is used instead), and add `arch=arm64` to the game build to skip the Intel half.

Then open the project with the engine you built, for example on an Apple silicon Mac:

```sh
../bin/godot.macos.editor.arm64 --editor --path project
```

After changing C++ code, run `scons` in `game/` again.

## Check that it works

```sh
../bin/godot.macos.editor.arm64 --headless --path project --import
../bin/godot.macos.editor.arm64 --headless --path project --script res://tests/smoke_test.gd
```

Every line should start with `PASS`.

## Add a C++ node

1. Create the class in `src/`, using `horde_director.h` and `.cpp` as the pattern.
2. Register it in `src/register_types.cpp`.
3. Run `scons`, and it appears in the editor's **Create New Node** window.
