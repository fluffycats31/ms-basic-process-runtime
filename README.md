# ms-basic-process-runtime
Microsoft Basic Process Runtime

## Target folder
* 29704.1000

## ben.dll
* Basic Environment

### First glance
It seems that ben.dll acts a API interface for bpdll.dll. It provides this by using the UnhandledExceptionFilter to handled forced exceptions from bpdll.dll to invoke functions without bpdll.dll actually needing them to be inside their IAT. Aslong as ben.dll is loaded into a process, a special crafted exception allows for one to invoke a large amount of functions thru ben.dll. This seems to be a way to prevent reverese engineering or allowing for segmentation of critical components that are currently not added. Mitigating the attack surface.

### Second glance
Looking funny now, ben.dll calls into bpdll.dll.

### Entry point
```c++
bool BenbpDllMain(HINSTANCE instance, uint32_t reason, void* reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        _cpu_features_init(instance, reason, reserved);
        ::BasepCurrentTopLevelFilter = RtlEncodePointer(nullptr);
        return RtlSetUnhandledExceptionFilter(UnhandledExceptionFilter);
    }

    return true;
}
```

### Unhandled Exception Handler
* qword_18000D600 is unknown but seems to be a global context, which is manually allocated via RtlAllocateHeap which is called by SetUnhandledExceptionFilter
* 0x10 is a reserved ExceptionFlag
* BasepCurrentTopLevelFilter is called via _guard_dispatch_icall_nop and takes in exception_pointers
* If process is being debugged the exception filter is skipped, seems to be a way to prevent live debugging of processes with this implemented
* BasepFillUEFInfo seems to fill something in that global context, lpTopLevelExceptionFilter. It records the memory type, allocation base, region size, mapped file name (unicode)

```c++
int32_t UnhandledExceptionFilter(PEXCEPTION_POINTERS exception_pointers) {
  if ((exception_pointers->ExceptionRecord->ExceptionFlags & 0x10) != 0 || NtCurrentPeb()->BeingDebugged)
        return EXCEPTION_CONTINUE_SEARCH;

  RtlAcquireSRWLockExclusive(&unk_18000D5F0);
  auto* decoded_pointer = RtlDecodePointer(BasepCurrentTopLevelFilter);
  if (decoded_pointer && (unsigned int)BasepFillUEFInfo(v2, qword_18000D600 + 568) && *(_QWORD *)qword_18000D600 == *(_QWORD *)(qword_18000D600 + 568) 
    && *(_QWORD *)(qword_18000D600 + 8) == *(_QWORD *)(qword_18000D600 + 576)
    && (v3 = *(_DWORD *)(qword_18000D600 + 16), v3 == *(_DWORD *)(qword_18000D600 + 584))
    && ((v3 & 0x1040000) == 0
     || *(_WORD *)(qword_18000D600 + 24) == *(_WORD *)(qword_18000D600 + 592)
     && !wcsnicmp(*(const wchar_t **)(qword_18000D600 + 32), *(const wchar_t **)(qword_18000D600 + 600), (unsigned __int64)*(unsigned __int16 *)(qword_18000D600 + 24) >> 1))) {
    RtlReleaseSRWLockExclusive(&unk_18000D5F0);
    result = guard_dispatch_icall_nop(exception_pointers);
    if (((result + 1) & 0xFFFFFFFD) == 0)
      return result;
    else if (!result)
        return NtCurrentPeb()->BeingDebugged == 0;
  } else
    RtlReleaseSRWLockExclusive(&unk_18000D5F0);

  return EXCEPTION_EXECUTE_HANDLER;
}
```

## bpdll.dll
* Basic Process Runtime