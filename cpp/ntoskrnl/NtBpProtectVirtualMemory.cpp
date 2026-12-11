NTSTATUS NtBpProtectVirtualMemory(HANDLE ProcessHandle, PVOID *BaseAddress, PSIZE_T RegionSize,
    ULONG NewProtect,
    PULONG OldProtect) {
    return NtProtectVirtualMemory(ProcessHandle, BaseAddress, RegionSize,
        NewProtect,
        OldProtect);
}