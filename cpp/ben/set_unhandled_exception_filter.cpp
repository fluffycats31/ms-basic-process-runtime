LPTOP_LEVEL_EXCEPTION_FILTER SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER filter) {
    BASEP_UEF_INFO info;
    PBASEP_UEF_CONTEXT context;

    RtlZeroMemory(&info, sizeof(info));

    context = BasepUEFContext;
    if (filter != nullptr) {
        if (!BasepFillUEFInfo(filter, &info)) {
            filter = nullptr;
        } else if (context == nullptr) {
            context = RtlAllocateHeap(NtCurrentPeb()->ProcessHeap, 0, sizeof(BASEP_UEF_CONTEXT));
            if (context == nullptr) {
                filter = nullptr;
            } else if (InterlockedCompareExchangePointer((PVOID volatile*)&BasepUEFContext, context, nullptr) != nullptr) {
                RtlFreeHeap(NtCurrentPeb()->ProcessHeap, 0, context);
                context = BasepUEFContext;
            }
        }
    }

    PVOID encoded = RtlEncodePointer(filter);
    RtlAcquireSRWLockExclusive(&BasepUEFLock);

    if (filter != nullptr) {
        context->Baseline = info;

        if ((info.Type & (MEM_IMAGE | MEM_MAPPED)) != 0 && context->Baseline.ImageName.Buffer != nullptr)
            context->Baseline.ImageName.Buffer = context->Baseline.ImageNameBuffer;
    }

    PVOID previous = BasepCurrentTopLevelFilter;
    BasepCurrentTopLevelFilter = encoded;
    RtlReleaseSRWLockExclusive(&BasepUEFLock);

    auto decoded = (LPTOP_LEVEL_EXCEPTION_FILTER)RtlDecodePointer(previous);
    if (decoded != nullptr && !BasepFillUEFInfo(decoded, nullptr))
        decoded = nullptr;

    return decoded;
}