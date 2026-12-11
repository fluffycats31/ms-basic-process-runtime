LPTOP_LEVEL_EXCEPTION_FILTER SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter) {
  void* Heap; // rdi
  __int64 BasepCurrentTopLevelFilter; // rsi
  __int64 n4; // rdx
  _OWORD *v5; // rax
  __int128 v7; // xmm1
  _QWORD v13[72]; // [rsp+20h] [rbp-258h] BYREF

  memset(v13, 0, 0x238uLL);
  if ( !lpTopLevelExceptionFilter )
    goto LABEL_4;

  if (!(unsigned int)BasepFillUEFInfo(lpTopLevelExceptionFilter, (__int64)v13)) {
    lpTopLevelExceptionFilter = 0;
LABEL_4:
    Heap = 0;
    goto LABEL_5;
  }

  Heap = ::Heap;
  if (!::Heap) {
    Heap = (void*)RtlAllocateHeap(NtCurrentPeb()->ProcessHeap, 0LL, 0x470LL);
    if (Heap) {
      if (_InterlockedCompareExchange64(&::Heap, (signed __int64)Heap, 0)) {
        RtlFreeHeap(NtCurrentPeb()->ProcessHeap, 0, Heap);
        Heap = ::Heap;
      }
    } else {
      Heap = 0;
      lpTopLevelExceptionFilter = 0;
    }
  }
LABEL_5:
  BasepCurrentTopLevelFilter = RtlEncodePointer(lpTopLevelExceptionFilter);
  RtlAcquireSRWLockExclusive(&unk_18000D5F0);
  
  if (lpTopLevelExceptionFilter) {
    n4 = 4LL;
    v5 = v13;
    Heap = (_OWORD *)Heap;

    do {
      *Heap = *v5;
      Heap[1] = v5[1];
      Heap[2] = v5[2];
      Heap[3] = v5[3];
      Heap[4] = v5[4];
      Heap[5] = v5[5];
      Heap[6] = v5[6];
      v7 = v5[7];
      v5 += 8;
      Heap[7] = v7;
      Heap += 8;
      --n4;
    } while ( n4 );

    *Heap = *v5;
    Heap[1] = v5[1];
    Heap[2] = v5[2];
    *((_QWORD *)Heap + 6) = *((_QWORD *)v5 + 6);
    if ((*(_DWORD *)(Heap + 16) & 0x1040000) != 0) {
      if (*(_QWORD *)(Heap + 32))
        *(_QWORD *)(Heap + 32) = Heap + 40;
    }
  }

  BasepCurrentTopLevelFilter = ::BasepCurrentTopLevelFilter;
  ::BasepCurrentTopLevelFilter = BasepCurrentTopLevelFilter;
  RtlReleaseSRWLockExclusive(&unk_18000D5F0);
  lpTopLevelExceptionFilter = RtlDecodePointer(BasepCurrentTopLevelFilter);
  lpTopLevelExceptionFilter = (LONG (__stdcall *)(struct _EXCEPTION_POINTERS *))lpTopLevelExceptionFilter;
  if (lpTopLevelExceptionFilter)
    return (LPTOP_LEVEL_EXCEPTION_FILTER)(-(__int64)((unsigned int)BasepFillUEFInfo((LPTOP_LEVEL_EXCEPTION_FILTER)lpTopLevelExceptionFilter, 0LL) != 0) & lpTopLevelExceptionFilter);

  return lpTopLevelExceptionFilter;
}