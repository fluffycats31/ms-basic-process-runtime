NTSTATUS NtBpWaitForMultipleObjects(ULONG Count, const HANDLE *Handles, WAIT_TYPE WaitType,
    BOOLEAN Alertable,
    PLARGE_INTEGER Timeout) {
    return NtWaitForMultipleObjects(Count, Handles, WaitType,
        Alertable,
        Timeout);
}