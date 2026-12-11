NTSTATUS NtBpCreateThreadEx(PHANDLE ThreadHandle, ACCESS_MASK DesiredAccess, PCOBJECT_ATTRIBUTES ObjectAttributes,
    HANDLE ProcessHandle,
    PUSER_THREAD_START_ROUTINE StartRoutine,
    PVOID Argument,
    ULONG CreateFlags,
    SIZE_T ZeroBits,
    SIZE_T StackSize,
    SIZE_T MaximumStackSize,
    PPS_ATTRIBUTE_LIST AttributeList) {
    if ((CreateFlags & ~(THREAD_CREATE_FLAGS_CREATE_SUSPENDED |
        THREAD_CREATE_FLAGS_SKIP_THREAD_ATTACH | THREAD_CREATE_FLAGS_HIDE_FROM_DEBUGGER |
        THREAD_CREATE_FLAGS_LOADER_WORKER | THREAD_CREATE_FLAGS_SKIP_LOADER_INIT |
        THREAD_CREATE_FLAGS_BYPASS_PROCESS_FREEZE)) != 0)
        return STATUS_INVALID_PARAMETER_7;

    return NtCreateThreadEx(ThreadHandle, DesiredAccess, ObjectAttributes,
        ProcessHandle,
        StartRoutine,
        Argument,
        CreateFlags,
        ZeroBits,
        StackSize,
        MaximumStackSize,
        AttributeList);
}