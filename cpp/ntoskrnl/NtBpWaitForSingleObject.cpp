NTSTATUS NtBpWaitForSingleObject(HANDLE Handle, BOOLEAN Alertable, PLARGE_INTEGER Timeout) {
    return NtWaitForSingleObject(Handle, Alertable, Timeout);
}