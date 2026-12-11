bool BenbpDllMain(HINSTANCE instance, uint32_t reason, void* reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        _cpu_features_init(instance, reason, reserved);
        ::BasepCurrentTopLevelFilter = RtlEncodePointer(nullptr);
        return RtlSetUnhandledExceptionFilter(UnhandledExceptionFilter);
    }

    return true;
}