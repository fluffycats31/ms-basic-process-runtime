bool BprtpEntry(HINSTANCE instance, uint32_t reason, void* reserved) {
    if (reason == DLL_PROCESS_ATTACH) 
        _security_init_cookie();
        
    return true;
}