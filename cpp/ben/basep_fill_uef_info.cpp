BOOLEAN BasepFillUEFInfo(PVOID address, PBASEP_UEF_INFO info) {
    MEMORY_BASIC_INFORMATION basic;
    MEMORY_REGION_INFORMATION region;

    if (VirtualQuery(address, &basic, sizeof(basic)) == 0)
        return FALSE;

    if ((basic.AllocationProtect & (PAGE_EXECUTE | PAGE_EXECUTE_READ |
            PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) == 0)
        return FALSE;

    if (info == nullptr)
        return TRUE;

    if (NtBpQueryVirtualMemory(NtCurrentProcess(), address, MemoryRegionInformation,
            &region,
            sizeof(region),
            nullptr) < 0)
        return FALSE;

    info->AllocationBase = basic.AllocationBase;
    info->RegionSize = region.RegionSize;
    info->Type = basic.Type;

    if ((info->Type & (MEM_IMAGE | MEM_MAPPED)) != 0) {
        if (NtBpQueryVirtualMemory(NtCurrentProcess(), address, MemoryMappedFilenameInformation,
                &info->ImageName,
                sizeof(UNICODE_STRING) + (MAX_PATH + 1) * sizeof(WCHAR),
                nullptr) < 0)
            RtlZeroMemory(&info->ImageName, sizeof(info->ImageName));
    }

    return TRUE;
}