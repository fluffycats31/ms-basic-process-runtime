NTSTATUS NtBpZeroTlsCellThread(ULONG TlsIndex) {
    return PsZeroTlsCellThread(TlsIndex);
}