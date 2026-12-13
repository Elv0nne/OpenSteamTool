#include "include/Trap.h"

#include "include/Log.h"

#include <windows.h>

namespace OSTPlatform::Trap {
namespace {

SRWLOCK g_handlerLock = SRWLOCK_INIT;
Handler g_handler = nullptr;
HandlerHandle g_handle = nullptr;

ExceptionKind FromWindowsExceptionCode(DWORD code) {
    switch (code) {
    case EXCEPTION_BREAKPOINT: return ExceptionKind::Breakpoint;
    case EXCEPTION_SINGLE_STEP: return ExceptionKind::SingleStep;
    default: return ExceptionKind::Other;
    }
}

LONG CALLBACK VehThunk(PEXCEPTION_POINTERS exceptionInfo) {
    // Runs inside Vectored Exception Handling: never log, lock user mutexes,
    // or allocate heap memory here.
    Handler handler = g_handler;
    if (!handler) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    if (!exceptionInfo || !exceptionInfo->ExceptionRecord || !exceptionInfo->ContextRecord) {
        return EXCEPTION_CONTINUE_SEARCH;
    }

    Context context(exceptionInfo->ContextRecord);
    const DWORD code = exceptionInfo->ExceptionRecord->ExceptionCode;
    const ExceptionKind kind = FromWindowsExceptionCode(code);

    const bool handled = handler(kind, context);
    return handled ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_CONTINUE_SEARCH;
}

PCONTEXT AsWindowsContext(void* nativeContext) {
    return static_cast<PCONTEXT>(nativeContext);
}

bool TryReadStackSlotRaw(uintptr_t address, uint64_t& out) {
    __try {
        out = *reinterpret_cast<const uint64_t*>(address);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool TryReadStackSlot(uintptr_t address, uint64_t& out) {
    return TryReadStackSlotRaw(address, out);
}

} // namespace

uint64_t Context::InstructionPointer() const {
    PCONTEXT context = AsWindowsContext(nativeContext_);
    if (!context) {
        return 0;
    }
    return context->Rip;
}

uint64_t Context::Argument(int index) const {
    PCONTEXT context = AsWindowsContext(nativeContext_);
    if (!context) {
        return 0;
    }

    switch (index) {
    case 1: return context->Rcx;
    case 2: return context->Rdx;
    case 3: return context->R8;
    case 4: return context->R9;
    default: {
        if (index <= 0) {
            return 0;
        }
        const uintptr_t slot = context->Rsp + static_cast<uintptr_t>(index) * 8;
        uint64_t value = 0;
        if (!TryReadStackSlot(slot, value)) {
            return 0;
        }
        return value;
    }
    }
}

void Context::EnableSingleStep() {
    PCONTEXT context = AsWindowsContext(nativeContext_);
    if (!context) {
        return;
    }
    context->EFlags |= 0x100;
}

HandlerHandle AddVectoredHandler(Handler handler) {
    if (!handler) {
        OSTP_LOG_DEBUG("AddVectoredHandler: handler is null");
        return nullptr;
    }

    AcquireSRWLockExclusive(&g_handlerLock);
    if (g_handle) {
        ReleaseSRWLockExclusive(&g_handlerLock);
        OSTP_LOG_DEBUG("AddVectoredHandler: handler already installed");
        return nullptr;
    }

    g_handler = handler;
    g_handle = AddVectoredExceptionHandler(1, VehThunk);
    HandlerHandle installed = g_handle;
    if (!installed) {
        const DWORD err = GetLastError();
        g_handler = nullptr;
        ReleaseSRWLockExclusive(&g_handlerLock);
        OSTP_LOG_WARN("AddVectoredExceptionHandler failed (error={})", err);
        return nullptr;
    }
    ReleaseSRWLockExclusive(&g_handlerLock);
    OSTP_LOG_DEBUG("AddVectoredExceptionHandler installed handle={}", installed);
    return installed;
}

void RemoveVectoredHandler(HandlerHandle handle) {
    AcquireSRWLockExclusive(&g_handlerLock);
    if (!handle || handle != g_handle) {
        ReleaseSRWLockExclusive(&g_handlerLock);
        OSTP_LOG_TRACE("RemoveVectoredHandler: ignoring stale handle {}", handle);
        return;
    }

    if (RemoveVectoredExceptionHandler(handle) == 0) {
        const DWORD err = GetLastError();
        ReleaseSRWLockExclusive(&g_handlerLock);
        OSTP_LOG_WARN("RemoveVectoredExceptionHandler failed (error={})", err);
        return;
    }
    g_handle = nullptr;
    g_handler = nullptr;
    ReleaseSRWLockExclusive(&g_handlerLock);
    OSTP_LOG_DEBUG("RemoveVectoredHandler removed handle={}", handle);
}

} // namespace OSTPlatform::Trap
