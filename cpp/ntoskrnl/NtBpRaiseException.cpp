// ICF-folded with NtRaiseException: same RVA 0x712e10, size 1691.
NTSTATUS NtBpRaiseException(PEXCEPTION_RECORD ExceptionRecord, PCONTEXT ContextRecord, BOOLEAN FirstChance) {
    return NtRaiseException(ExceptionRecord, ContextRecord, FirstChance);
}