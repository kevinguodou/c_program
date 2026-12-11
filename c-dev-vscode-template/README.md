# C Development Template for VS Code (macOS)

A small, reusable C17 project template for macOS using Apple/Homebrew Clang, clangd, CodeLLDB, and CMake.

## 1. Install the toolchain

```bash
xcode-select --install
brew install cmake llvm
```

If `clangd` is not found after installing LLVM, add Homebrew LLVM to your zsh PATH:

```bash
# Apple Silicon
 echo 'export PATH="$(brew --prefix llvm)/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc
```

On Intel Macs, `brew --prefix llvm` normally resolves under `/usr/local`; the same command works.

Verify:

```bash
clang --version
clangd --version
cmake --version
lldb --version
```

## 2. Create a VS Code profile

1. Open VS Code → Manage (gear) → Profiles → Create Profile.
2. Name it `C Development` and choose **Empty Profile**.
3. Open this folder in the new profile. VS Code will recommend the extensions listed in `.vscode/extensions.json`.
4. Install the recommended extensions and reload the window.

Recommended extensions:
- `llvm-vs-code-extensions.vscode-clangd`
- `vadimcn.vscode-lldb`
- `ms-vscode.cmake-tools`

Do not install/enable Microsoft's `ms-vscode.cpptools` IntelliSense alongside clangd in this profile; keep one language intelligence provider.

## 3. Build and run

Open the project folder in VS Code, then:

- `Terminal → Run Build Task` → `CMake: Build Debug`
- `Run and Debug` → `C: Debug (LLDB)` or press `F5`

The first build configures the project and creates `build/compile_commands.json`, which clangd uses for accurate include paths and compile flags.

You can also build in a terminal:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_C_COMPILER=clang
cmake --build build --parallel
./build/c_app
```

## 4. Project structure

```text
.
├── .vscode/                 # Workspace editor, build, and debug configuration
├── include/                 # Public headers
├── src/                     # C implementation files
├── CMakeLists.txt           # C17 build definition
└── .clang-format            # Shared formatting rules
```

## Notes

- This template targets native macOS development on Apple Silicon or Intel Macs.
- It uses C17 and warning flags, but does not promote warnings to errors.
- If you change compilers or major build options, delete `build/` and configure again.
- Keep machine-specific paths out of the repository; use local VS Code user settings for those.
