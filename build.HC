#define HCNOB_IMPLEMENTATION
#include "hcnob.HH"

U0 Main() {
  // Recompile build.HC automatically if source updated
  HCNobGoRebuildUrself();

  HCNobCmd cmd;
  MemSet(&cmd, 0, sizeof(HCNobCmd));

  HCNobLog(HCNOB_INFO, "=== Compiling target with hcc ===");

  HCNobCmdAppend(&cmd, HCNOB_COMPILER);
  HCNobCmdAppend(&cmd, "hello.HC");
  HCNobCmdAppend(&cmd, "-o");
  HCNobCmdAppendExe(&cmd, "hello");

  if (HCNobCmdRunSync(&cmd)) {
    HCNobLog(HCNOB_INFO, "Compilation succeeded!");
  } else {
    HCNobLog(HCNOB_ERROR, "Compilation failed!");
  }

  HCNobCmdFree(&cmd);
}

Main;
