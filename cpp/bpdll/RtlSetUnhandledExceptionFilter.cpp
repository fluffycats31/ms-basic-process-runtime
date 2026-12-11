void RtlSetUnhandledExceptionFilter(PVOID TopLevelExceptionFilter) {
    RtlpTopLevelExceptionFilter = RtlEncodePointer(TopLevelExceptionFilter);
}