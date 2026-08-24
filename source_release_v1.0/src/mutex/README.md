# Mutex module

| File | Original |
|------|----------|
| `mutex.c` | `trunk/bsp/libdvr/src/misc/mutex.c` |
| `../include/Mutex_api.h` | `trunk/vfware/Include/APIs/Mutex.h` |
| `../include/CMutex.h` | `trunk/vfware/Include/MultiTask/Mutex.h` |
| `../include/PAL/Mutex.h` | `trunk/bsp/include/PAL/Mutex.h` |

`mutex.c` implements `MutexCreate`, `MutexEnter`, `MutexLeave` using `pthread_mutex_t`.

`CMutex` is a C++ RAII wrapper around the C API.

**Note:** `mutex.c` depends on `ts_malloc` and DVR debug headers from the full BSP. Use as reference or link against product `libdvr`.
