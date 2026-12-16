# T37 AUTOSAR and ECU architecture

This topic is an outline. It is optional. Many system-programmer roles never open an AUTOSAR project, and the ones that do train on a vendor stack this repository does not include. There is no example target and no solved exercise.

## Why it is optional

AUTOSAR is an architecture and a set of specifications for automotive ECUs, not a language feature. Classic and Adaptive are different platforms. Learning them well means a toolchain, a basic software configuration, and a project to generate. The C++ you need underneath is already in this course: ownership, startup, communication layouts, diagnostics, and a bounded runtime. Take this outline when a job or a codebase actually sits on AUTOSAR.

## Concept map

**Classic Platform** is the common embedded ECU shape. Software components talk through a runtime environment (RTE) that the generators turn into C interfaces. Below that, basic software covers communication (CAN, LIN, Ethernet), diagnostics, non-volatile memory, and the OS. Configuration is mostly tools and ARXML, not hand-written dispatch. The habit that matches this course is a static architecture: priorities, buffers, and interfaces decided before the image is built.

**Adaptive Platform** targets richer ECUs, often POSIX, with C++ services that come and go. `ara::com` is the communication API. Services are offered and found rather than only wired at compile time. The process model, the execution management, and the functional clusters (communication, diagnostics, persistency, and others) replace the single static RTE image. You still do not get an unbounded allocator on a safety-related path for free.

**SOME/IP** is a service protocol used on Ethernet: methods, events, and fields, with a serialization layout. It is closer to the "who publishes this signal" question than to a CAN database, but the bytes still have a length and an endianness (T36).

**Service discovery** is how an Adaptive client finds a provider. A discovered service can disappear. The client needs a timeout and a defined behavior when the provider is gone, the same way a CAN counter timeout needs a safe state.

**Lifecycle.** Classic and Adaptive both care about startup, run, and shutdown. Shutdown that does not join threads or that writes non-volatile memory half-way is the same bug as a detached thread (T25) and a destructor that throws (T24). Execution management in Adaptive starts and stops processes. Your `main` is not the only thing that decides when you run.

**Fault handling and degraded modes.** A fault is detected, recorded, and reacted to. A degraded mode is a designed behavior with less function, not an accidental continue-after-error. The watchdog, the CRC, and the drop counter in this course are the small versions of that idea. A stack adds diagnostic event managers and a specified reaction. The reaction still has to be tested.

## How it connects

- T35 is the Linux process and service view Adaptive often sits on. Classic is usually a smaller RTOS (T34).
- T36 is the bus the communication cluster configures. AUTOSAR does not remove the need to understand a frame.
- The capstone is the shape of a bounded consumer. A generated RTE buffer has the same review question: what happens when it is full, and who is joined at shutdown.

## If you study it later

Use the vendor's introductory project. Trace one signal from a software component to the bus, and one diagnostic service from the request to the application. Write down the startup and shutdown order. Do not start by memorizing module abbreviations.
