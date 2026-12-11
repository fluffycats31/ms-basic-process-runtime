NTSTATUS NtBpQueryVirtualMemory(HANDLE ProcessHandle, PVOID BaseAddress, MEMORY_INFORMATION_CLASS MemoryInformationClass,
    PVOID MemoryInformation,
    SIZE_T MemoryInformationLength,
    PSIZE_T ReturnLength) {
    switch (MemoryInformationClass)
    {
    case MemoryBasicInformation:
    case MemoryMappedFilenameInformation:
    case MemoryRegionInformation:
    case MemoryWorkingSetExInformation:
    case MemoryImageInformation:
    case MemoryRegionInformationEx:
    case MemoryImageExtensionInformation:
        break;

    default:
        return STATUS_INVALID_PARAMETER_3;
    }

    return MmQueryVirtualMemory(ProcessHandle, BaseAddress, MemoryInformationClass,
        MemoryInformation,
        MemoryInformationLength,
        ReturnLength,
        2);
}