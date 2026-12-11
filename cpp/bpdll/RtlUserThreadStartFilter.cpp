EXCEPTION_DISPOSITION RtlUserThreadStartFilter(PEXCEPTION_POINTERS ExceptionInfo, PVOID EstablisherFrame) {
    auto Filter = (EXCEPTION_DISPOSITION (*)(PEXCEPTION_POINTERS))RtlDecodePointer(RtlpTopLevelExceptionFilter);

    if (Filter != nullptr)
        return Filter(ExceptionInfo);

    return RtlUnhandledExceptionFilter2(ExceptionInfo);
}