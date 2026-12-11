__int64 ZwBpQueryPerformanceCounter() {
  __int64 syscall_number = 12;
  if (SharedUserData->SystemCall & 1) != 0)
    __asm { int     2Eh; DOS 2+ internal - EXECUTE COMMAND }
        else
    __asm { syscall; Low latency system call }
    __asm { ret }
}