NTSTATUS NtBpTerminateThread(HANDLE ThreadHandle, NTSTATUS ExitStatus) {
    return NtTerminateThread(ThreadHandle, ExitStatus);
}