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

### Third glance
What the fuck am I smoking?

### Entry point
```c++
bool BenbpDllMain(HINSTANCE instance, uint32_t reason, void* reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        _cpu_features_init(instance, reason, reserved);
        ::BasepCurrentTopLevelFilter = RtlEncodePointer(nullptr);
        RtlSetUnhandledExceptionFilter(UnhandledExceptionFilter);
    }

    return true;
}
```

### Exception handler between the dlls
* `bpdll.dll` has no import table; `ben.dll` imports 121 functions from it.
* bpdll to ben is one encoded pointer at `bpdll+0x57260`. `LdrpInitializeProcess` sets it to `RtlEncodePointer(nullptr)`, `BenbpDllMain` puts `ben!UnhandledExceptionFilter` in it.
* `RtlUserThreadStart` runs the thread entry in a `__try` (`0x4267`-`0x4277`). Its filter (`0x43af0`) decodes the pointer and calls it with the exception pointers; null falls back to `RtlUnhandledExceptionFilter2`.
* `ben!UnhandledExceptionFilter` calls the pointer at `ben+0xD620`, set by `SetUnhandledExceptionFilter`.
* `BasepFillUEFInfo` records allocation base, region size, type and mapped file name. The record is `0x238` bytes; `SetUnhandledExceptionFilter` keeps two of them in a `0x470` block at `ben+0xD600`, under the lock at `ben+0xD5F0`.
* `UnhandledExceptionFilter` skips nested exceptions and debugged processes, compares the fresh record to the baseline, then calls the filter. A changed region means no call. Result: `-1` and `1` pass, `0` becomes `!BeingDebugged`, anything else becomes `1`.
* One pointer, one argument (`PEXCEPTION_POINTERS`). The exception selects nothing; the target is whoever called `SetUnhandledExceptionFilter`.

```c++
typedef struct _BASEP_UEF_INFO {
    PVOID AllocationBase;
    SIZE_T RegionSize;
    ULONG Type;
    UNICODE_STRING ImageName;
    WCHAR ImageNameBuffer[MAX_PATH + 1];
} BASEP_UEF_INFO, *PBASEP_UEF_INFO;

typedef struct _BASEP_UEF_CONTEXT {
    BASEP_UEF_INFO Baseline;
    BASEP_UEF_INFO Current;
} BASEP_UEF_CONTEXT, *PBASEP_UEF_CONTEXT;
```

Sources: `cpp/ben/basep_fill_uef_info.cpp`, `cpp/ben/set_unhandled_exception_filter.cpp`, `cpp/ben/unhandled_exception_filter.cpp`, `cpp/ben/entry.cpp`, `cpp/bpdll/RtlSetUnhandledExceptionFilter.cpp`, `cpp/bpdll/RtlUserThreadStartFilter.cpp`.

## bpdll.dll
* Basic Process Runtime

## ntoskrnl.exe
* Windows Kernel

## NtBpXxx Functions
* NtBpFlushBuffersFile
* NtBpManageProcessTlsInformation
* NtBpTestAlert
* NtBpFlushInstructionCache
* NtBpReadFile
* NtBpWriteFile
* NtBpClose
* NtBpWaitForMultipleObjects
* NtBpWaitForSingleObject
* NtBpGetCurrentProcessorNumberEx
* NtBpManageProcessDynamicFunctionTable
* NtBpZeroTlsCellThread
* NtBpCreateThreadEx
* NtBpTerminateProcess
* NtBpTerminateThread
* NtBpAlertThreadByThreadIdEx
* NtBpWaitForAlertByThreadId
* NtBpResetEvent
* NtBpSetEventEx
* NtBpQueryPerformanceCounter
* NtBpDelayExecution
* NtBpAllocateVirtualMemoryEx
* NtBpMapViewOfSectionEx
* NtBpUnmapViewOfSectionEx
* NtBpFreeVirtualMemory
* NtBpQueryVirtualMemory
* NtBpProtectVirtualMemory

### The base rules
* All functions have no x-refs anywhere in the binary
* All functions are not exported

So where is this? IDA won't show us normally. The actual references live at KeBasicServiceDescriptorTable.

## Overlooked security to hooking the all NtBpXxx functions
KeBasicServiceDescriptorTable holds a pointer to the service table base which is normally KiBasicServiceTable. KeBasicServiceDescriptorTable sits inside ALMOSTRO which a read/write section, meaning anyone can patch the service table base to be inside their own driver. Then modify the entries to be relative to functions inside their own driver as well. KiBasicServiceTable is not protected by patchguard, KeBasicServiceDescriptorTable lives inside .rdata but we never touch it, so no issues there.

## Dump of KiBasicServiceTable
```text
idx  RVA        VA            Name
  0  0x0083af80  0x14083af80  NtBpAllocateVirtualMemoryEx
  1  0x0083dcd0  0x14083dcd0  NtBpFreeVirtualMemory
  2  0x0083d4f4  0x14083d4f4  NtBpMapViewOfSectionEx
  3  0x0083db68  0x14083db68  NtBpUnmapViewOfSectionEx
  4  0x0084b2bc  0x14084b2bc  NtBpProtectVirtualMemory
  5  0x00847e78  0x140847e78  NtBpQueryVirtualMemory
  6  0x007e2594  0x1407e2594  NtBpTerminateProcess
  7  0x007e25ac  0x1407e25ac  NtBpTerminateThread
  8  0x007e0568  0x1407e0568  NtBpCreateThreadEx
  9  0x007e0138  0x1407e0138  NtBpManageProcessDynamicFunctionTable
 10  0x007e0158  0x1407e0158  NtBpZeroTlsCellThread
 11  0x007e0120  0x1407e0120  NtBpGetCurrentProcessorNumberEx
 12  0x0081e3ec  0x14081e3ec  NtBpQueryPerformanceCounter
 13  0x007e5ef8  0x1407e5ef8  NtBpAlertThreadByThreadIdEx
 14  0x007e5f10  0x1407e5f10  NtBpWaitForAlertByThreadId
 15  0x008184a8  0x1408184a8  NtBpResetEvent
 16  0x008184c0  0x1408184c0  NtBpSetEventEx
 17  0x007b2f48  0x1407b2f48  NtBpWaitForSingleObject
 18  0x007b2f28  0x1407b2f28  NtBpWaitForMultipleObjects
 19  0x0062c9c8  0x14062c9c8  NtBpTestAlert
 20  0x00712840  0x140712840  NtBpContinueEx
 21  0x00712e10  0x140712e10  NtBpRaiseException
 22  0x007b2c18  0x1407b2c18  NtBpClose
 23  0x0078c40c  0x14078c40c  NtBpReadFile
 24  0x0078c460  0x14078c460  NtBpWriteFile
 25  0x00820f98  0x140820f98  NtBpDelayExecution
 26  0x006ee580  0x1406ee580  NtBpFlushInstructionCache
 27  0x005e7f84  0x1405e7f84  NtBpFlushBuffersFile
 28  0x0062bf5c  0x14062bf5c  NtBpManageProcessTlsInformation
```

# Resources
http://h4c.team/en/posts/115
https://x.com/yarden_shafir/status/2130815660834070545
https://x.com/yarden_shafir/status/2130798786520002752
https://www.geoffchappell.com/studies/windows/km/ntoskrnl/inc/api/ntexapi_x/kuser_shared_data/index.htm
https://winbindex.m417z.com/
https://ntdoc.m417z.com
https://j00ru.vexillium.org/syscalls/nt/64/
https://x.com/XenoPanther/status/2118787839207092657