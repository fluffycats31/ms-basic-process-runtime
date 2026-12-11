# ms-basic-process-runtime
Microsoft Basic Process Runtime

## ben.dll
* Basic Environment

### First glance
It seems that ben.dll acts a API interface for bpdll.dll. It provides this by using the UnhandledExceptionFilter to handled forced exceptions from bpdll.dll to invoke functions without bpdll.dll actually needing them to be inside their IAT. Aslong as ben.dll is loaded into a process, a special crafted exception allows for one to invoke a large amount of functions thru ben.dll. This seems to be a way to prevent reverese engineering or allowing for segmentation of critical components that are currently not added. Mitigating the attack surface.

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

## bpdll.dll
* Basic Process Runtime