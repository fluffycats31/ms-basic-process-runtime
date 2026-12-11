NTSTATUS NtBpFreeVirtualMemory(HANDLE ProcessHandle, PVOID *BaseAddress, PSIZE_T RegionSize,
    ULONG FreeType) {
    if ((FreeType & ~(MEM_COALESCE_PLACEHOLDER | MEM_PRESERVE_PLACEHOLDER |
        MEM_DECOMMIT | MEM_RELEASE)) != 0)
        return STATUS_INVALID_PARAMETER_4;

    return NtFreeVirtualMemory(ProcessHandle, BaseAddress, RegionSize, 
        FreeType);
}