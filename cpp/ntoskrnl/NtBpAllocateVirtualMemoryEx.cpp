NTSTATUS NtBpAllocateVirtualMemoryEx(HANDLE ProcessHandle, PVOID *BaseAddress, PSIZE_T RegionSize,
    ULONG AllocationType,
    ULONG PageProtection,
    PMEM_EXTENDED_PARAMETER ExtendedParameters,
    ULONG ExtendedParameterCount) {
    if ((AllocationType & ~(MEM_COMMIT | MEM_RESERVE | MEM_REPLACE_PLACEHOLDER |
        MEM_RESERVE_PLACEHOLDER | MEM_RESET | MEM_TOP_DOWN | MEM_RESET_UNDO)) != 0)
        return STATUS_INVALID_PARAMETER_4;

    return MmAllocateVirtualMemory(ProcessHandle, BaseAddress, RegionSize,
        AllocationType,
        PageProtection,
        ExtendedParameters,
        ExtendedParameterCount,
        KeGetCurrentThread()->PreviousMode,
        0,
        0,
        0);
}