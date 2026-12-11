NTSTATUS NtBpManageProcessTlsInformation(PPROCESS_TLS_INFORMATION TlsInformation, ULONG TlsInformationLength) {
    return NtSetInformationProcess(NtCurrentProcess(), ProcessTlsInformation, TlsInformation,
        TlsInformationLength);
}