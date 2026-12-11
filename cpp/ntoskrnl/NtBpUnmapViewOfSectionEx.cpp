NTSTATUS NtBpUnmapViewOfSectionEx(HANDLE ProcessHandle, PVOID BaseAddress, ULONG Flags) {
    if ((Flags & ~(MEM_COALESCE_PLACEHOLDER | MEM_PRESERVE_PLACEHOLDER)) != 0)
        return STATUS_INVALID_PARAMETER_3;

    return NtUnmapViewOfSectionEx(ProcessHandle, BaseAddress, Flags);
}