// ICF-folded with NtContinueEx: same RVA 0x712840, size 1478.
NTSTATUS NtBpContinueEx(PCONTEXT ContextRecord, PVOID ContinueArgument) {
    return NtContinueEx(ContextRecord, ContinueArgument);
}