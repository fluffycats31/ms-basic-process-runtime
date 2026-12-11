NTSTATUS NtBpQueryPerformanceCounter(PLARGE_INTEGER PerformanceCounter, PLARGE_INTEGER PerformanceFrequency) {
    return NtQueryPerformanceCounter(PerformanceCounter, PerformanceFrequency);
}