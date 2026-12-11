NTSTATUS NtBpDelayExecution(BOOLEAN Alertable, PLARGE_INTEGER DelayInterval) {
    return NtDelayExecution(Alertable, DelayInterval);
}