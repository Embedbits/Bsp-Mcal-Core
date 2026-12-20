# CoreSync – start synchronization of the cores
MCAL Driver (`CoreSync_Lib`)

In a multi-core project one core (the **system core**) initializes the supply and the clocks of the MCU, the other
cores have to wait for it. The Startup calls this module for it:

| Function | Called by | Meaning |
|---|---|---|
| `CoreSync_Set_SystemReady()` | system core | The system is initialized, the waiting cores may run |
| `CoreSync_Wait_SystemReady()` | waiting cores | Returns when the system is initialized (no time limit) |
| `CoreSync_Get_ModuleVersion()` | - | Version of the module |

The interface is the same for all MCU families. The implementation belongs to the family: a semaphore, a mailbox or the
start of the other core, if the system core starts it. The Startup does not know which one is used. It links
`CoreSync_Lib` only in a multi-core project.

Application code shall only include `CoreSync_Port.h`.

## STM32H7 implementation

Both cores of STM32H745 / H747 / H755 / H757 run after reset, the signal is **HSEM semaphore 0** (module `Hsem`):

- `CoreSync_Set_SystemReady()` locks it and the system core keeps it. The second call returns
  `CORESYNC_REQUEST_ERROR`, the semaphore is already locked.
- `CoreSync_Wait_SystemReady()` waits until it is locked.

**Semaphore 0 is reserved for the module**, the firmwares use the semaphores from 1.

MCUs without the HSEM (STM32H7R / STM32H7S) have one core: `CoreSync_Set_SystemReady()` returns
`CORESYNC_REQUEST_ERROR`, `CoreSync_Wait_SystemReady()` shall not be called.

## License

This project is licensed under the [CC BY-NC](../LICENSE.md) license.
You are free to use, modify, and share for **non-commercial purposes** with attribution.
