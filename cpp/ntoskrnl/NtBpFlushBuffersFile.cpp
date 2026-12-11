NTSTATUS NtBpFlushBuffersFile(HANDLE FileHandle, PIO_STATUS_BLOCK IoStatusBlock) {
    return NtFlushBuffersFileEx(FileHandle, 0, nullptr,
        0,
        IoStatusBlock);
}