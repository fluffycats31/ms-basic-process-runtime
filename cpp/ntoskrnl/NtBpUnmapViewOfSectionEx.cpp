NTSTATUS NtBpUnmapViewOfSectionEx(HANDLE ProcessHandle, PVOID BaseAddress, ULONG Flags) {
    if ((Flags & 0xFFFFFFFC) != 0)
        return STATUS_INVALID_PARAMETER_3;

    return NtUnmapViewOfSectionEx(ProcessHandle, BaseAddress, Flags);
}