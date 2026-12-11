NTSTATUS NtBpManageProcessDynamicFunctionTable(HANDLE ProcessHandle, PVOID DynamicFunctionTableInformation, ULONG Length) {
    return NtSetInformationProcess(ProcessHandle, ProcessDynamicFunctionTableInformation, DynamicFunctionTableInformation,
        Length);
}