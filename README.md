# Core Module  
Includes DWT (`Dwt_Lib`) + ITM (`Itm_Lib`)

The **Core** module aggregates Cortex-M trace/debug capabilities into a single
coherent subsystem. It bundles the two MCAL modules:

- DWT – performance counters  
- ITM – trace stimulus ports  

`CoreSync` (`CoreSync_Lib`) synchronizes the start of the cores of a multi-core MCU, see
[CoreSync/README.md](CoreSync/README.md).

The STM32H7 branch covers all STM32H7 lines incl. STM32H7R3 / H7R7 / H7S3 / H7S7 (Ral family STM32H7RS). ITM enables
the trace clock (TRACECLKEN) and the debug clock (DBGCKEN) of STM32H7R / H7S DBGMCU instead of the trace port and
D1 / D3 debug clocks.  

---

## 🧩 Architecture Overview
```
Core/
 ├── CoreSync/
 │   └── Tests/ (UnitTests, IntegrationTests)
 ├── Dwt/
 │   └── Tests/ (UnitTests, IntegrationTests)
 ├── Itm/
 │   └── Tests/ (UnitTests, IntegrationTests)
 └── CMakeLists.txt
```
---

## 🚀 Features

- Centralized system-level configuration
- Optional version reporting
- Consistent error propagation
- Shared trace enable (`DEMCR.TRCENA`) - deinitialization of one module keeps
  trace enabled while the other one is still in use

---

## 🧪 Tests

Both modules register host unit tests (RegMem + CMock) and integration tests on
target (STM32H7 Nucleo boards), see `EmBi_Platform/CMake/UnitTesting` and
`EmBi_Platform/CMake/IntegrationTesting`:
```
ctest --preset STM32H743xI_UnitTest -L "Dwt|Itm"
ctest --preset STM32H743xI_IntegrationTest -L "Dwt|Itm"
```

---

## 🛠 CMake Integration
```
add_library(Core_Lib ...)  
target_link_libraries(Core_Lib  
    PRIVATE  
        Dwt_Lib
        Itm_Lib
)  
target_include_directories(Core_Lib PUBLIC .)
```
Usage:
```
target_link_libraries(App PRIVATE Core_Lib)
```
Or independently:
```
target_link_libraries(App PRIVATE Dwt_Lib Itm_Lib)
```
---

## License

This project is licensed under the **Creative Commons Attribution–NonCommercial 4.0 International (CC BY-NC 4.0)**.

You are free to use, modify, and share this work for **non-commercial purposes**, provided appropriate credit is given.

See [LICENSE.md](LICENSE.md) for full terms or visit [creativecommons.org/licenses/by-nc/4.0](https://creativecommons.org/licenses/by-nc/4.0/).

---

## Authors

- **Mr.Nobody** — [embedbits.com](https://embedbits.com)

Contributions are welcome! Please open a pull request.

---

## 🌐 Useful Links

- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)
- [Azure DevOps](https://azure.microsoft.com/en-us/services/devops/)
- [Embedbits Github](https://github.com/Embedbits)
- [CC BY-NC 4.0 License](https://creativecommons.org/licenses/by-nc/4.0/)