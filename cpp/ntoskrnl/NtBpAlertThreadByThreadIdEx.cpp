NTSTATUS NtBpAlertThreadByThreadIdEx(HANDLE ThreadId, PRTL_SRWLOCK Lock) {
    return NtAlertThreadByThreadIdEx(ThreadId, Lock);
}