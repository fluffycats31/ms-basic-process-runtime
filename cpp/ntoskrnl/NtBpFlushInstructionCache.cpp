NTSTATUS NtBpFlushInstructionCache(HANDLE ProcessHandle, PVOID BaseAddress, SIZE_T Length) {
    return NtFlushInstructionCache(ProcessHandle, BaseAddress, Length);
}