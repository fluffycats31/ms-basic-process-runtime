NTSTATUS NtBpWaitForAlertByThreadId(PVOID Address, PLARGE_INTEGER Timeout) {
    return NtWaitForAlertByThreadId(Address, Timeout);
}