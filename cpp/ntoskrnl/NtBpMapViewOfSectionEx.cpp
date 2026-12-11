NTSTATUS NtBpMapViewOfSectionEx(HANDLE SectionHandle, HANDLE ProcessHandle, PVOID *BaseAddress,
    PLARGE_INTEGER SectionOffset,
    PSIZE_T ViewSize,
    ULONG AllocationType,
    ULONG PageProtection,
    PMEM_EXTENDED_PARAMETER ExtendedParameters,
    ULONG ExtendedParameterCount) {
    if ((AllocationType & ~(MEM_RESERVE | MEM_RESERVE_PLACEHOLDER | MEM_TOP_DOWN |
        MEM_PHYSICAL | MEM_DIFFERENT_IMAGE_BASE_OK)) != 0)
        return STATUS_INVALID_PARAMETER_6;

    return MiMapViewOfSectionExCommon(SectionHandle, ProcessHandle, 0,
        BaseAddress,
        SectionOffset,
        ViewSize,
        AllocationType,
        PageProtection,
        ExtendedParameters,
        ExtendedParameterCount,
        0,
        0,
        KeGetCurrentThread()->PreviousMode,
        0);
}