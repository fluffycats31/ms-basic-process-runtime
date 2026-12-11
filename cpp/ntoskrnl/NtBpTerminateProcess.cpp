NTSTATUS NtBpTerminateProcess(HANDLE ProcessHandle, NTSTATUS ExitStatus) {
    return NtTerminateProcess(ProcessHandle, ExitStatus);
}