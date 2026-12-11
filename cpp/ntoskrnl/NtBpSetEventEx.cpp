NTSTATUS NtBpSetEventEx(HANDLE EventHandle, PLONG PreviousState, PVOID LockAddress) {
    return NtSetEventEx(EventHandle, PreviousState, LockAddress);
}