int32_t UnhandledExceptionFilter(PEXCEPTION_POINTERS exception_pointers) {
  if ((exception_pointers->ExceptionRecord->ExceptionFlags & 0x10) != 0 || NtCurrentPeb()->BeingDebugged)
        return EXCEPTION_CONTINUE_SEARCH;

  RtlAcquireSRWLockExclusive(&unk_18000D5F0);
  auto* decoded_pointer = RtlDecodePointer(BasepCurrentTopLevelFilter);
  if (decoded_pointer && (unsigned int)BasepFillUEFInfo(v2, qword_18000D600 + 568) && *(_QWORD *)qword_18000D600 == *(_QWORD *)(qword_18000D600 + 568) 
    && *(_QWORD *)(qword_18000D600 + 8) == *(_QWORD *)(qword_18000D600 + 576)
    && (v3 = *(_DWORD *)(qword_18000D600 + 16), v3 == *(_DWORD *)(qword_18000D600 + 584))
    && ((v3 & 0x1040000) == 0
     || *(_WORD *)(qword_18000D600 + 24) == *(_WORD *)(qword_18000D600 + 592)
     && !wcsnicmp(*(const wchar_t **)(qword_18000D600 + 32), *(const wchar_t **)(qword_18000D600 + 600), (unsigned __int64)*(unsigned __int16 *)(qword_18000D600 + 24) >> 1))) {
    RtlReleaseSRWLockExclusive(&unk_18000D5F0);
    result = guard_dispatch_icall_nop(exception_pointers);
    if (((result + 1) & 0xFFFFFFFD) == 0)
      return result;
    else if (!result)
        return NtCurrentPeb()->BeingDebugged == 0;
  } else
    RtlReleaseSRWLockExclusive(&unk_18000D5F0);

  return EXCEPTION_EXECUTE_HANDLER;
}