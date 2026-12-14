# ITM – Instrumentation Trace Macrocell  
MCAL Driver (`Itm_Lib`)

The **Instrumentation Trace Macrocell (ITM)** module provides access to Cortex-M
instrumentation tracing channels (ITM stimulus ports). This driver exposes a clean
API for transmitting trace data, enabling timestamps, and controlling synchronization.

> **STM32C0 (Cortex-M0+):** ARMv6-M has no ITM, TPIU and SWO. On branch
> `Dev/STM32C0` the module keeps the common API without hardware access:
> `Itm_Init`, `Itm_Get_DefaultConfig`, `Itm_PortEnable` and `Itm_PortDisable`
> return `ITM_REQUEST_ERROR`, state getters return `ITM_FLAG_INACTIVE`, transmit
> and configuration functions return immediately. Debug output has to use
> another channel (e.g. RTT or USART). `Itm_Lib` does not depend on `Rcc_Lib`
> on STM32C0.

---

## 🧩 Architecture Overview

Itm_Lib
 ├── Itm_Port.h
 ├── Itm_Types.h
 ├── Itm.c/.h
 └── Config (optional)

Application code shall only include `Itm_Port.h`.

---

## 🚀 Features

- Transmission of 8/16/32-bit debug messages via ITM ports
- Supports all 32 ITM channels (ITM_PORT_0 – ITM_PORT_31)
- Timestamping enable/disable
- Synchronization enable/disable
- Busy-state and transmit-state reporting
- Simple initialization and deinitialization
- Non-blocking transmission - data are dropped when ITM / port is disabled or the
  port FIFO is not drained in time (no debugger with SWV connected)
- STM32H5: SWO output configured in DBGMCU (trace clock, asynchronous trace pin)
  and TPIU, SWO prescaler derived from core clock (HCLK) provided by `Rcc_Lib`

---

## 📦 Public API Summary

### Initialization

itm_ModuleVersion_t Itm_Get_ModuleVersion(void);  
itm_RequestState_t  Itm_Init(itm_Config_t *config);  
void                Itm_Deinit(void);  
itm_RequestState_t  Itm_Get_DefaultConfig(itm_Config_t *config);

### Port Control

itm_RequestState_t Itm_PortEnable(itm_Port_t port);  
itm_RequestState_t Itm_PortDisable(itm_Port_t port);

### Timestamp Control

Itm_Set_TimestampEnable(void);  
Itm_Set_TimestampDisable(void);

### Sync Control

Itm_Set_SyncEnable(void);  
Itm_Set_SyncDisable(void);

### Data Transmission

Itm_Transmit_8b (itm_Port_t port, uint8_t data);  
Itm_Transmit_16b(itm_Port_t port, uint16_t data);  
Itm_Transmit_32b(itm_Port_t port, uint32_t data);

### Status

Itm_Get_TransmitState(itm_Port_t port);  
Itm_Get_BusyState(void);

---

## ⚙️ Configuration Structure

typedef struct
{
    itm_Port_t          PortId;
    itm_FunctionState_t TimestampState;
    itm_FunctionState_t SyncState;
    itm_FreqHz_t        SwoClk;
} itm_Config_t;

Default configuration (`Itm_Get_DefaultConfig`): port 0, timestamps and sync
disabled, SWO clock 2 MHz.

---

## 🛠 CMake Integration

add_library(Itm_Lib ...)  
target_include_directories(Itm_Lib PUBLIC .)

Usage:

target_link_libraries(App PRIVATE Itm_Lib)

---

## License

This project is licensed under the [CC BY-NC](LICENSE.md) license.  
You are free to use, modify, and share for **non-commercial purposes** with attribution.