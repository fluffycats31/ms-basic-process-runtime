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