# μEDP: micro Event-Driven Programming Framework (formerly CIEDPC)

![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)
![Language: C](https://img.shields.io/badge/Language-Pure%20C-blue.svg)
![Tools: GCC/GDB/CMake](https://img.shields.io/badge/Tools-GCC%20%7C%20GDB%20%7C%20CMake-lightgrey.svg)
![Platform: Agnostic](https://img.shields.io/badge/Platform-STM32%20|%20ESP32%20|%20Linux-green.svg)
![Status: Active Development](https://img.shields.io/badge/Status-Active%20Development-orange.svg)

**μEDP** is an open-source, event-driven embedded framework designed to bring clarity, portability, and testability to resource-constrained and real-time systems. It is built on the **Active Object** model and combines an event-driven core with **urtos** (a customized FreeRTOS kernel), **proto** (Protothread-based step sequencing), and the **PLTF** testing toolkit.

The core goal is to achieve **"Zero-Touch Porting"**: enabling the porting of application logic between platforms (STM32, ESP32, Linux) without changing the core source code.

Video demonstrations of μEDP in action can be found at [docs/videos](./docs/videos/uedp-introduction-v112.webm).

For more details, see the [Documentation](#-documentation) section.

Feel free to star the project and contribute to its development. Your support is greatly appreciated!

---

## 🎯 Goals & Vision

- **Decouple Control Logic from Hardware & RTOS Details:** Keep application state machines (`FSM`/`TSM`), data handling, and fault reactions clean and portable across target architectures and simulation environments.
- **Combine Deterministic Event Orchestration with Preemptive Execution:** Pair responsive event handling with **urtos** task scheduling so compute-heavy or blocking workloads do not stall system control and fault handling.
- **Keep Lightweight Sequences Simple with `proto`:** Express linear, non-blocking step sequences cleanly without unnecessary task or stack overhead outside `FSM`/`TSM` logic.
- **Enable Early, Repeatable Testing via `PLTF`:** Support host/simulation verification, behavioral checks, and runtime/timing inspection before and during hardware bring-up.
- **Provide an Open, Maintainable Foundation:** Offer clear conventions, modular boundaries, and practical tooling for building reliable embedded firmware and automated test workflows.

---

## 🚀 Key Features - Released & Future Development

- **[SAD]** Separate Architecture Design: Clear layering between App Layer — μEDP Framework — PAL (Platform Abstraction Layer).
- **[PSP]** Priority Scheduling Policy: Priority-based multitasking scheduling using bitmasks, optimizing response time for events.
- **[APE]** Safe LIFO-nested FIFO Atomic Priority Escalation: Support for temporary priority escalation for urgent tasks, ensuring critical events are handled promptly without preemption issues using the S-LnF (Safe LIFO-nested FIFO) mechanism.
- **[DMP]** Deterministic Memory Pooling: Minimizing fragmentation and ensuring deterministic behavior for real-time systems with automatic atomic void size scaling of memory pools.
- **[D2MP]** Data-to-Message Passing: Support for passing values and references (zero-copy), automatically adapting to 32/64-bit pointer sizes.
- **[HSMC]** Hybrid State Machine Control: Integration of mode management (TSM) and micrologic (FSM) for clear system organization.
- **[PLD]** Parse-able Logical Descriptor: A YAML-based declarative syntax (μE-LS) for describing Task/TSM/FSM logic, parsed and validated by the PLTF pipeline to automatically generate application implementation code (`app.c`).
- **[PPLP]** Plug-N-Play Logging Pipeline: Three-layer logging system `itnlog` → `logdp` → `rprintf/xprintf` supporting safe log collection and forwarding from Core to backend.
- **[MPS]** Modular Porting Support: Abstracted hardware access and services in the PAL, enabling easy porting to new platforms with predefined interfaces and configurations.
- **[OCE]** Out-Context Execution Service: Support for executing tasks in an out-of-context manner, with a READY/service state and urgent task scheduling integrated into the task scheduler.
- **[FCR]** Fatal Code Return: A mechanism for handling fatal errors and returning error codes, ensuring robust error handling and system stability.
- **[PLTF]** Portable Local Test Framework: A framework for writing and running tests with YAML syntax and a simple test runner, enabling easy testing and validation of application logic. The PLTF pipeline (PLD/μE-LS → generated code) lives in the `pltf` submodule.
- **[PSE]** Pub/Sub Engine: A publish-subscribe mechanism for decoupled communication between tasks, allowing for flexible and scalable event handling.
- **[SIF]** Safe Input Filter: A mechanism for safely filtering and validating input data, ensuring that only valid and expected data is processed by the system.
- **[IOMS]** I/O Mapping Shell: A shell for mapping certain operations to I/O hardware, enabling command-based control and interaction with hardware components.
- **[SOCI]** Safe Out-Core Interaction: Ensuring safe and efficient interaction between the Core infrastructure and the external data flow, preventing issues such as data corruption and ensuring Core stability.
- **[URTOS]** urtos Preemptive Execution (planned): Integration of the customized FreeRTOS kernel so compute-heavy or blocking workloads run as preemptive tasks beside the event-driven Core.
- **[PROTO]** proto Step Sequencing (planned): Protothread-based linear, non-blocking step sequences for logic that does not belong in an `FSM`/`TSM`.

---

## 🏗 System Architecture

```mermaid
graph LR
    subgraph App[Application Layer]
        Config[App Config app_cfg.h]
        Declaration[App Logic declaration/]
        Logic[Main App Logic app.c]
    end

    subgraph Core[μEDP Core]
        Task[Task Scheduler & Task Objects]
        Msg[Message Pools & Manager]
        Timer[Timer Service]
        SM[TSM/FSM Engine]
        Proto["proto Step Sequencer (planned)"]
        Itnlog[Event Logger itnlog]
        Oce[OCE Service ocesvc]
    end

    subgraph PAL[Platform Abstraction Layer]
        Urtos["urtos Kernel (customized FreeRTOS, planned)"]
        Arch[Architecture-Specific HAL]
        Logdp[Log Dispatcher logdp]
        Rprintf[Redirectable printf]
        Memrp[Memory Profiler memrp]
    end

    PAL -->|Hardware Access| Core
    Core -->|Event-Driven API| App
    App -->|Configuration| Core
    App -->|Configuration| PAL
    App -->|Logging| PAL
    Core -->|Logging| PAL
```

---

## 📂 Directory Structure

```text
μEDP/
├── sources/                         # All μEDP source code
│   ├── core/                        # Core logic of μEDP
│   │   ├── inc/                     # uedp_core.h, uedp_task.h, uedp_msg.h, uedp_timer.h, uedp_fsm.h, uedp_tsm.h,
│   │   │                            # uedp_fcr.h, uedp_itnlog.h, uedp_ocesvc.h
│   │   └── src/                     # Scheduler, task, message, timer, FSM/TSM, FCR, itnlog, and OCE service implementations
│   ├── pal/                         # BACKEND (Platform Abstraction Layer)
│   │   ├── pal_core.h               # Unified declarations for the whole PAL and system services
│   │   ├── service/                 # Hardware services (hardware mapping)
│   │   │   ├── logdp/               # pal_logdp.h/.c — dispatches logs to multiple backends
│   │   │   ├── memrp/               # pal_memrp.h/.c — memory profiling per platform
│   │   │   └── rprintf/             # pal_rprintf.h/.c — redirectable printf
│   │   └── arch/                    # Chip/platform-specific implementations
│   │       ├── linux/
│   │       ├── stm32f103/
│   │       ├── stm32h723/
│   │       └── esp32s3/
│   ├── app/                         # User-defined application logic
│   │   ├── config/                  # app_cfg.h, core_cfg.h, pal_cfg.h
│   │   ├── declaration/             # app_decl.h — business logic design declarations
│   │   ├── kconfig/                 # core.kconfig, pal.kconfig, decl.kconfig
│   │   ├── app.c                    # Main implementation of application logic
│   │   ├── lstaxizer.yaml           # Target μE-LS file that BST inserts testobj content into
│   │   └── interface - deprecated/  # No longer used
│   ├── common/                      # Shared utilities and data structures
│   │   ├── container/               # Pure-C FIFO, linked list, ring buffer
│   │   ├── encryp/libcrc8/          # CRC8 library
│   │   ├── kconfiglib/              # Kconfig terminal (menuconfig)
│   │   └── xprintf/                 # Log string formatting and output to multiple backends
│   └── test/                        # BST (Basic Software Test)
│       ├── testobj/                 # Testobjs (vir-/phy-/logic- prefix + versioning), see sources/test/README.md
│       ├── insert.py                # Quickly inserts a testobj's content into sources/app/lstaxizer.yaml
│       └── deprecated/              # Legacy test01-04, kept for reference only
├── pltf/                            # Git submodule: code generation pipeline from Kconfig + PLD/μE-LS, see docs/vni/pltf-design.md
├── docs/                            # Documentation (vni: Vietnamese, eng: English, comp: comparisons, qpc, review, ...)
├── deprecated/                      # Legacy scripts and configuration
├── build/                           # Build output directory (currently contains only README.md)
├── gitsp.py                         # GUI tool for managing submodule branches/commits
├── .gitsp-submodules.json           # Submodule rules (branch, commit) per branch
├── .gitmodules                      # Submodule declaration for pltf
├── CMakeLists.txt
├── Kconfig
└── Dockerfile / docker-compose.yaml
```

The contents of `pltf/` (kconfigspec, pycdscriptor, templates, ...) live in the submodule repository. Initialize the submodule before browsing it (see the section below).

---

## 🔗 Submodule & Branch Management (gitsp)

`pltf` is integrated as a git submodule pointing to `https://github.com/The-Personal-Toolsetation/pltf.git`. On the `release` branch, the submodule is pinned to commit `8c7de349` (branch `snap/Rv1.1.7`).

```bash
git clone --recurse-submodules <repo-url>
# or, if already cloned:
git submodule update --init --recursive
```

`gitsp.py` is a tkinter GUI that reads `.gitsp-submodules.json` to manage submodule branches/commits per μEDP branch: it detects drift between the pinned commit and its branch, and applies rules in bulk across multiple branches. Protected branches: `main`, `release`, `feat`, `fix`, `integration`.

```bash
python gitsp.py
```

---

## 📝 Documentation

Information about the API, memory pool planning, and porting guides to other MCUs can be found in the [User Manual](./docs/vni/user-manual.md) (Vietnamese) and the [User Manual (English)](./docs/eng/user-manual-en.md).

The architecture design is documented in [arch-design](./docs/vni/arch-design.md) ([English version](./docs/eng/arch-design-en.md)).

A comparison of the event-driven model (μEDP/CIEDPC) with RTOS-based designs is available in [μEDP vs FreeRTOS](./docs/comp/uedp-vs-freertos.md).

A detailed comparison of μEDP/CIEDPC with the QP/C framework is available in [μEDP vs QP/C](./docs/comp/uedp-vs-qpc.md).

The PLD/μE-LS declarative syntax (Task/TSM/FSM description via YAML) is documented in [uels-syntax.md](./docs/vni/uels-syntax.md). The syntax has reached a concluded, stable design ready for the codegen implementation phase. The pipeline that turns this YAML into generated Kconfig declarations and application code (`app.c`) is documented in [pltf-design.md](./docs/vni/pltf-design.md) ([English version](./docs/eng/pltf-design-en.md)).

Testobj-based BST (Basic Software Test) validation for the PLD/μE-LS pipeline follows a dedicated naming convention and versioning scheme, documented in [sources/test/README.md](./sources/test/README.md).

To see documents still in progress, switch to the `doc` branch.

The documentation is primarily in Vietnamese (`docs/vni/`), with English versions being added progressively (`docs/eng/`). Community contributions are welcome to help expand the documentation.

---

## 🤝 Contributing

This project is developed by **Shang Huang (Huynh Thanh Sang)**. Contributions for bug reports or feature proposals are welcome via GitHub Issues.

From v1.1.5, **Minminie06 (Nguyen Hoang Hai Minh)** has joined the project as a contributor, focusing on the development, refactor and documentation for any leftover features and improvements. Contributions from the community are always welcome, and we encourage you to submit pull requests for any enhancements or bug fixes.

**License:** MIT.
