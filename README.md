# Core Module  
Includes DWT (`Dwt_Lib`) + ITM (`Itm_Lib`)

The **Core** module aggregates Cortex-M trace/debug capabilities into a single
coherent subsystem. It bundles the two MCAL modules:

- DWT – performance counters  
- ITM – trace stimulus ports  

---

## 🧩 Architecture Overview
```
Core/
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

The modules register host unit tests (RegMem + CMock) and integration tests on
target, see `EmBi_Platform/CMake/UnitTesting` and
`EmBi_Platform/CMake/IntegrationTesting`:
```
ctest --preset STM32C031x6_UnitTest -L "Dwt|Itm|Scb"
ctest --preset STM32C031x6_IntegrationTest -L "Dwt|Itm|Scb"
```

On STM32C0 (Cortex-M0+) only Scb accesses hardware - Dwt and Itm keep the
common API without the DWT counters and ITM, which ARMv6-M does not have (see
their README).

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