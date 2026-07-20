# hcnob

**hcnob** is a minimalist, header-only build library for [HolyC](https://github.com/Jamesbarford/holyc-lang), heavily inspired by Tsoding's [`nob.h`](https://github.com/tsoding/nob.h). 

It allows you to write build systems for HolyC projects directly in HolyC itself, utilizing the `hcc` compiler.

## Features

- **Single Header**: Include `hcnob.HH` directly in your build script.
- **Go-Rebuild-Urself**: Automatically recompiles `build.HC` when the build script is modified.
- **Cross-Platform**: Executable extension handling (`.exe` on Windows) and shell integration.
- **`hcc` Compatible**: Tailored to work with Jamesbarford's `holyc-lang` compiler runtime and foreign C library declarations.

## Quick Start

### 1. Add `hcnob.HH` to your repository

Copy `hcnob.HH` into your project root.

### 2. Create `build.HC`

```c
#define HCNOB_IMPLEMENTATION
#include "hcnob.HH"

U0 Main() {
  // Automatically recompile build.HC if modified
  HCNobGoRebuildUrself();

  HCNobCmd cmd;
  MemSet(&cmd, 0, sizeof(HCNobCmd));

  HCNobLog(HCNOB_INFO, "=== Compiling Project ===");

  HCNobCmdAppend(&cmd, HCNOB_COMPILER);
  HCNobCmdAppend(&cmd, "main.HC");
  HCNobCmdAppend(&cmd, "-o");
  HCNobCmdAppendExe(&cmd, "main");

  if (HCNobCmdRunSync(&cmd)) {
    HCNobLog(HCNOB_INFO, "Build successful!");
  } else {
    HCNobLog(HCNOB_ERROR, "Build failed!");
  }

  HCNobCmdFree(&cmd);
}

Main;
