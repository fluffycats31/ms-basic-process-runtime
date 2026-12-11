NTSTATUS NtBpAllocateVirtualMemoryEx(HANDLE ProcessHandle, PVOID *BaseAddress, PSIZE_T RegionSize,
    ULONG AllocationType,
    ULONG PageProtection,
    PMEM_EXTENDED_PARAMETER ExtendedParameters,
    ULONG ExtendedParameterCount) {
    if ((AllocationType & 0xFEE38FFF) != 0)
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