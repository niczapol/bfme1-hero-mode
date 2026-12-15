# Hero Mode · BFME 1.03

[Module 7c2](https://github.com/niczapol/bfme1-hero-mode/releases/tag/preview-7c2.1) · [C++](sdk_check.cpp) · [File hashes](selected_profile.h)

The checker reads the local installation and verifies the 7c2 module, its configuration, the original game executable, the asset catalog, the list of BIG archives and 17 resources. It supports one specific BFME 1.03 file set. Build the checker from source and place it alongside `hero-mode.dll` and `hero-mode.ini`.

Программа сверяет модуль 7c2, настройки, исполняемый файл игры, каталог ресурсов, список архивов BIG и 17 ресурсов. Поддерживается одна редакция BFME 1.03. Соберите программу из исходников и поместите рядом с `hero-mode.dll` и `hero-mode.ini` из технического выпуска и укажите свой путь к игре.

```powershell
.\HeroMode-Check.exe --validate "D:\Games\BFME"
```

## Build · Сборка

LLVM MinGW · Windows · C++17 · x86

```powershell
i686-w64-mingw32-clang++ -std=c++17 -O2 -static -municode -s compatibility/sdk_check.cpp -o HeroMode-Check.exe -lbcrypt
```
