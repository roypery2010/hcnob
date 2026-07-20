#ifndef HCNOB_HH
#define HCNOB_HH

// ============================================================================
// Libc Interop for hcc (Note: lowercase "c")
// ============================================================================

extern "c" I64 system(U8 *command);
extern "c" I64 sprintf(U8 *str, U8 *format, ...);
extern "c" I64 printf(U8 *format, ...);
extern "c" U0  exit(I64 status);

// ============================================================================
// Settings & Constants
// ============================================================================

#if defined(_WIN32) || defined(__WIN32__) || defined(WIN32)
  #define HCNOB_EXE_EXT ".exe"
#else
  #define HCNOB_EXE_EXT ""
#endif

#ifndef HCNOB_COMPILER
  #define HCNOB_COMPILER "hcc"
#endif

#define HCNOB_INFO    0
#define HCNOB_WARNING 1
#define HCNOB_ERROR   2

// Dynamic Command Array
class HCNobCmd {
  U8 **args;
  I64 capacity;
  I64 count;
};

// ============================================================================
// Implementation
// ============================================================================
#ifdef HCNOB_IMPLEMENTATION

U0 HCNobLog(I64 level, U8 *fmt, ...) {
  if (level == HCNOB_INFO) {
    printf("[INFO] ");
  } else if (level == HCNOB_WARNING) {
    printf("[WARN] ");
  } else if (level == HCNOB_ERROR) {
    printf("[ERROR] ");
  }
  
  U8 buf[1024];
  sprintf(buf, fmt);
  printf("%s\n", buf);
}

U0 HCNobReserve(HCNobCmd *cmd, I64 elem_size) {
  if (cmd->count >= cmd->capacity) {
    I64 new_cap = cmd->capacity * 2;
    if (new_cap == 0) new_cap = 16;
    
    U8 **new_array = CAlloc(new_cap * elem_size);
    if (cmd->args) {
      MemCpy(new_array, cmd->args, cmd->count * elem_size);
      Free(cmd->args);
    }
    cmd->args = new_array;
    cmd->capacity = new_cap;
  }
}

U0 HCNobCmdAppend(HCNobCmd *cmd, U8 *arg) {
  HCNobReserve(cmd, sizeof(U8*));
  cmd->args[cmd->count] = StrNew(arg);
  cmd->count++;
}

U0 HCNobCmdAppendExe(HCNobCmd *cmd, U8 *name) {
  U8 buf[256];
  sprintf(buf, "%s%s", name, HCNOB_EXE_EXT);
  HCNobCmdAppend(cmd, buf);
}

U0 HCNobCmdFree(HCNobCmd *cmd) {
  I64 i;
  for (i = 0; i < cmd->count; i++) {
    Free(cmd->args[i]);
  }
  if (cmd->args) {
    Free(cmd->args);
  }
  cmd->args = NULL;
  cmd->capacity = 0;
  cmd->count = 0;
}

U0 HCNobCmdPrint(HCNobCmd *cmd) {
  I64 i;
  printf("[CMD] ");
  for (i = 0; i < cmd->count; i++) {
    printf("%s ", cmd->args[i]);
  }
  printf("\n");
}

U8 *HCNobCmdToOptStr(HCNobCmd *cmd) {
  I64 total_len = 0;
  I64 i;
  
  for (i = 0; i < cmd->count; i++) {
    total_len += StrLen(cmd->args[i]) + 1;
  }
  
  U8 *result = CAlloc(total_len + 1);
  U8 *ptr = result;
  
  for (i = 0; i < cmd->count; i++) {
    I64 len = StrLen(cmd->args[i]);
    MemCpy(ptr, cmd->args[i], len);
    ptr += len;
    *ptr = ' ';
    ptr++;
  }
  *ptr = 0;
  
  return result;
}

I64 HCNobCmdRunSync(HCNobCmd *cmd) {
  HCNobCmdPrint(cmd);
  U8 *cmd_str = HCNobCmdToOptStr(cmd);
  
  I64 ret = system(cmd_str);
  Free(cmd_str);
  
  return (ret == 0);
}

I64 HCNobNeedsRebuild(U8 *target, U8 *source) {
  U8 test_cmd[512];
  
  // Test if target binary exists
  sprintf(test_cmd, "test -f %s", target);
  I64 target_exists = system(test_cmd);
  
  if (target_exists != 0) {
    return 1; // Target missing, rebuild needed
  }

  // Check if source is newer than target
  sprintf(test_cmd, "test %s -nt %s", source, target);
  I64 source_newer = system(test_cmd);
  
  return (source_newer == 0);
}

U0 HCNobGoRebuildUrself() {
  U8 target_buf[256];
  sprintf(target_buf, "build%s", HCNOB_EXE_EXT);

  if (HCNobNeedsRebuild(target_buf, "build.HC")) {
    HCNobLog(HCNOB_INFO, "Build script changed. Recompiling with hcc...");
    
    HCNobCmd rebuild_cmd;
    MemSet(&rebuild_cmd, 0, sizeof(HCNobCmd));
    
    HCNobCmdAppend(&rebuild_cmd, HCNOB_COMPILER);
    HCNobCmdAppend(&rebuild_cmd, "build.HC");
    HCNobCmdAppend(&rebuild_cmd, "-o");
    HCNobCmdAppendExe(&rebuild_cmd, "build");

    if (HCNobCmdRunSync(&rebuild_cmd)) {
      HCNobCmdFree(&rebuild_cmd);
      HCNobLog(HCNOB_INFO, "Rebuild successful! Relaunching...");
      
      U8 relaunch[256];
      sprintf(relaunch, "./build%s", HCNOB_EXE_EXT);
      system(relaunch);
      exit(0);
    }
    
    HCNobCmdFree(&rebuild_cmd);
  }
}

#endif // HCNOB_IMPLEMENTATION
