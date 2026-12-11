LONG UnhandledExceptionFilter(PEXCEPTION_POINTERS exception_pointers) {
    if ((exception_pointers->ExceptionRecord->ExceptionFlags & EXCEPTION_NESTED_CALL) != 0 ||
        NtCurrentPeb()->BeingDebugged)
        return EXCEPTION_CONTINUE_SEARCH;

    RtlAcquireSRWLockExclusive(&BasepUEFLock);

    auto filter = (LPTOP_LEVEL_EXCEPTION_FILTER)RtlDecodePointer(BasepCurrentTopLevelFilter);
    if (filter == nullptr) {
        RtlReleaseSRWLockExclusive(&BasepUEFLock);
        return EXCEPTION_EXECUTE_HANDLER;
    }

    PBASEP_UEF_CONTEXT context = BasepUEFContext;
    if (!BasepFillUEFInfo(filter, &context->Current) ||
        context->Baseline.AllocationBase != context->Current.AllocationBase ||
        context->Baseline.RegionSize != context->Current.RegionSize ||
        context->Baseline.Type != context->Current.Type ||
        ((context->Baseline.Type & (MEM_IMAGE | MEM_MAPPED)) != 0 &&
         (context->Baseline.ImageName.Length != context->Current.ImageName.Length ||
          _wcsnicmp(context->Baseline.ImageName.Buffer, context->Current.ImageName.Buffer,
              context->Baseline.ImageName.Length / sizeof(WCHAR)) != 0))) {
        RtlReleaseSRWLockExclusive(&BasepUEFLock);
        return EXCEPTION_EXECUTE_HANDLER;
    }

    RtlReleaseSRWLockExclusive(&BasepUEFLock);

    LONG result = filter(exception_pointers);
    if (result == EXCEPTION_CONTINUE_EXECUTION || result == EXCEPTION_EXECUTE_HANDLER)
        return result;

    if (result == EXCEPTION_CONTINUE_SEARCH)
        return NtCurrentPeb()->BeingDebugged == 0;

    return EXCEPTION_EXECUTE_HANDLER;
}