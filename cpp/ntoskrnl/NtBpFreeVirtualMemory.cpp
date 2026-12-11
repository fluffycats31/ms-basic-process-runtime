NTSTATUS NtBpFreeVirtualMemory(HANDLE ProcessHandle, PVOID *BaseAddress, PSIZE_T RegionSize,
    ULONG FreeType) {
    if ((FreeType & 0xFFFF3FFC) != 0)
        return STATUS_INVALID_PARAMETER_4;

    return NtFreeVirtualMemory(ProcessHandle, BaseAddress, RegionSize, 
        FreeType);
}