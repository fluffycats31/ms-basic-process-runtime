NTSTATUS NtBpResetEvent(HANDLE EventHandle, PLONG PreviousState) {
    return NtResetEvent(EventHandle, PreviousState);
}