# OEP

**OEP** is an advanced header-only obfuscation library providing comprehensive protections against static and dynamic analysis. It is highly configurable, extremely modular, and can be embedded directly with no separate compilation step needed. 

No dependencies required.

***

## Features

- **Compile-time string encryption**
- **Compile-time string hashing**
- **Integer/value obfuscation**
- **Data hiding & scattering**
- **Control flow obfuscation**
- **Function pointer obfuscation**
- **Import hiding**
- **Direct syscalls**
- **Anti-debugging**
- **Anti-VM/Sandbox detection**
- **Code integrity verification**
- **Metamorphic code generation**
- **Compile-time randomization**
- **Full modular configuration**

***

## Usage

```cpp
#include "OEP.hpp"
```

**String Encryption:**
```cpp
const char* msg = OEP_STR("secret message");
// automatically decrypted at runtime only

// multi-layer encryption with polymorphic re-encryption
const char* secure = OEP_STR_LAYERED("ultra secret");

// stack-based with auto-cleanup on scope exit
auto stack_str = OEP_STR_STACK("temporary secret");

// wide string encryption
const wchar_t* wide = OEP_WSTR(L"wide string secret");
```

**String Hashing:**
```cpp
// compile-time hash (computed at build time)
constexpr uint32_t hash = OEP_HASH("kernel32.dll");

// use for API hiding
void* k32 = OEP::imports::getModuleBase(OEP_HASH("kernel32.dll"));
```

**Obfuscated Values:**
```cpp
// basic obfuscation
int key = OEP_INT(0xDEADBEEF);

// MBA (mixed boolean arithmetic) obfuscation
auto mba_val = OEP_MBA(42);

// encrypted compile-time constants
int magic = OEP_CONST(0xCAFEBABE);

// obfuscated arithmetic operations
int sum = OEP_ADD(x, y);
int diff = OEP_SUB(x, y);
```

**Boolean Obfuscation:**
```cpp
// obfuscated true/false using opaque predicates
if (OEP_TRUE) {
    // always executes, but looks complex in disassembly
}

// obfuscate any boolean expression
bool result = OEP_BOOL(x > 0 && y < 100);
```

**Control Flow Obfuscation:**
```cpp
// obfuscated if/else with opaque predicates
OEP_IF(is_authenticated)
    process_secure_data();
OEP_ELSE
    handle_error();

// flatten control flow via state machine
auto safe_val = OEP_FLATTEN([](int v) { return v * 2; }, user_val);

// insert junk code
OEP_JUNK();
OEP_JUNK_FLOW();
```

**Anti-Debug:**
```cpp
// comprehensive check (crashes if debugger detected)
OEP_ANTI_DEBUG();

// analysis check with advanced techniques
OEP_CHECK_ANALYSIS();

// inline check (scatter these throughout your code)
OEP_INLINE_CHECK();
```

**Anti-VM/Sandbox:**
```cpp
// comprehensive check (crashes if VM/sandbox detected)
OEP_ANTI_VM();

// or just check
if (OEP_CHECK_VM()) {
    // running in VM/sandbox
}
```

**Integrity Verification:**
```cpp
// check if function is hooked
if (OEP_DETECT_HOOK(VirtualAlloc)) {
    // function has been hooked!
}

// verify multiple functions
bool clean = OEP::integrity::verifyFunctions(&func1, &func2);
```

***

## Configuration

Tweak features by defining feature macros **before** including the header:

```cpp
#define OEP_ENABLE_METAMORPHIC 0
#define OEP_ENABLE_STRING_ENCRYPTION 1
#include "OEP.hpp"
```

### Configuration Options

- `OEP_ENABLE_ALL` – Master on/off switch (default: 1)
- `OEP_ENABLE_STRING_ENCRYPTION` – String encryption (default: 1)
- `OEP_ENABLE_VALUE_OBFUSCATION` – Integer/value obfuscation (default: 1)
- `OEP_ENABLE_CONTROL_FLOW` – Control flow obfuscation (default: 1)
- `OEP_ENABLE_ANTI_DEBUG` – Anti-debugging features (default: 1)
- `OEP_ENABLE_FUNCTION_OBFUSCATION` – Function pointer obfuscation (default: 1)
- `OEP_ENABLE_DATA_HIDING` – Data scattering/polymorphic values (default: 1)
- `OEP_ENABLE_METAMORPHIC` – Metamorphic code generation (default: 1)
- `OEP_ENABLE_COMPILE_TIME_RANDOM` – Compile-time randomization (default: 1)
- `OEP_ENABLE_IMPORT_HIDING` – Dynamic API resolution (default: 1)
- `OEP_ENABLE_SYSCALLS` – Direct syscall support (default: 1)
- `OEP_ENABLE_ANTI_VM` – Anti-VM/sandbox detection (default: 1)
- `OEP_ENABLE_INTEGRITY_CHECKS` – Code integrity verification (default: 1)
- `OEP_ANTI_DEBUG_RESPONSE` – Response to debugger detection: 0=ignore, 1=crash, 2=fake data (default: 1)

All features are **enabled by default**. For minimal configuration:

```cpp
#define OEP_ENABLE_ALL 0                      // disable everything first
#define OEP_ENABLE_STRING_ENCRYPTION 1        // enable only what you need
#define OEP_ENABLE_VALUE_OBFUSCATION 1
#include "OEP.hpp"
```

Performance-focused configuration:

```cpp
#define OEP_ENABLE_METAMORPHIC 0              // disable heavy features
#define OEP_ENABLE_CONTROL_FLOW 0
#include "OEP.hpp"
```

***

## Kernel Mode Support

OEP supports Windows kernel mode drivers (WDM/KMDF). Kernel mode is automatically detected when WDK headers are present (`_KERNEL_MODE`, `NTDDI_VERSION`, `_NTDDK_`, `_WDMDDK_`), or can be forced with `OEP_KERNEL_MODE 1`.

**Important:** Due to the constraints of kernel mode (no STL, no CRT atexit, no C++20 concepts), most obfuscation features are **disabled by default** in kernel mode. See the feature table below for details.

### Kernel Mode Internals

In kernel mode, OEP provides STL-compatible replacements and kernel primitives:

| Component | User Mode | Kernel Mode |
|-----------|-----------|-------------|
| Thread Safety | `std::mutex` | `KSPIN_LOCK` via `kernel_spinlock` |
| Atomics | `std::atomic<T>` | `Interlocked*` via `kernel_atomic<T>` |
| Memory Allocation | `new`/`HeapAlloc` | `ExAllocatePool2`/`ExFreePoolWithTag` |
| Random Entropy | `QueryPerformanceCounter`, PIDs, heap addresses | `KeQueryPerformanceCounter`, `KeQueryInterruptTime`, KASLR, pool addresses |
| Debugger Detection | PEB `BeingDebugged`, `IsDebuggerPresent` | `KdDebuggerEnabled`, `KdDebuggerNotPresent`, `PsIsProcessBeingDebugged` |
| Debug Registers | `GetThreadContext` | Direct `__readdr()` intrinsic |
| Exception Safety | SEH (`__try/__except`) | `MmIsAddressValid` checks |
| Type Traits | `<type_traits>` | Custom `std::is_integral`, `std::enable_if`, etc. |
| Index Sequence | `std::index_sequence` | Custom implementation |
| Array | `std::array<T, N>` | Custom implementation |
| Rotate | `std::rotl`/`std::rotr` | Custom implementation |

### Kernel Mode Feature Availability

**Enabled in kernel mode:**
- `OEP_ENABLE_COMPILE_TIME_RANDOM` - compile-time and runtime random generation
- `OEP_ENABLE_ANTI_DEBUG` - kernel debugger detection
- String hashing (`OEP_HASH`, `OEP_HASH_CI`, `OEP_HASH_WIDE`) - consteval, always works

**Disabled in kernel mode (compile to no-ops):**

| Feature | Reason Disabled | Effect |
|---------|-----------------|--------|
| `OEP_ENABLE_STRING_ENCRYPTION` | Uses static destructors requiring `atexit` | `OEP_STR(s)` → `(s)` |
| `OEP_ENABLE_VALUE_OBFUSCATION` | Uses C++20 concepts and `std::bit_cast` | `OEP_INT(x)` → no obfuscation |
| `OEP_ENABLE_CONTROL_FLOW` | Depends on MBA from value obfuscation | `OEP_IF` → regular `if` |
| `OEP_ENABLE_FUNCTION_OBFUSCATION` | Uses C++20 concepts | `OEP_CALL(f)` → no obfuscation |
| `OEP_ENABLE_DATA_HIDING` | Uses `std::unique_ptr` | `OEP_SCATTER` unavailable |
| `OEP_ENABLE_METAMORPHIC` | Uses `std::initializer_list` | Metamorphic functions unavailable |
| `OEP_ENABLE_IMPORT_HIDING` | PEB walking needs usermode structures | `OEP_IMPORT` unavailable |
| `OEP_ENABLE_ANTI_VM` | Uses usermode APIs (`GetSystemInfo`, registry) | `OEP_ANTI_VM()` → no-op |
| `OEP_ENABLE_INTEGRITY_CHECKS` | Requires `VirtualQuery` | Hook detection unavailable |
| `OEP_ENABLE_SYSCALLS` | Already in kernel, not applicable | `OEP_SYSCALL_NUMBER` → 0 |

### Kernel Anti-Debug Techniques

The kernel mode anti-debug uses these detection methods:

1. **KdDebuggerEnabled** - Global kernel flag set when kernel debugger is attached
2. **KdDebuggerNotPresent** - Inverse flag (false = debugger present)
3. **PsIsProcessBeingDebugged** - Per-process debug port check (dynamically resolved via `MmGetSystemRoutineAddress`)
4. **Debug Registers** - Direct `__readdr()` intrinsic to read DR0-DR3 hardware breakpoints
5. **Timing Analysis** - `KeQueryPerformanceCounter` vs RDTSC comparison for step detection


### Kernel Random Entropy Sources

Runtime random in kernel mode combines multiple entropy sources:
- `__rdtsc()` - CPU cycle counter
- `PsGetCurrentProcess()` / `PsGetCurrentThread()` - KASLR randomized addresses
- `PsGetCurrentProcessId()` / `PsGetCurrentThreadId()` - Process/thread IDs
- `KeQueryPerformanceCounter()` - High-precision timer
- `KeQuerySystemTime()` - System time
- `KeQueryInterruptTime()` - Interrupt time (very high resolution)
- Pool allocation address - KASLR randomized heap location
- Stack address - KASLR randomized

All sources are mixed using xorshift64* for fast, quality pseudorandom output.

***

## API Reference

### String Encryption

- `OEP_STR(s)` – Compile-time encrypted string, decrypts at runtime
- `OEP_STR_LAYERED(s)` – Multi-layer encrypted string with polymorphic re-encryption
- `OEP_STR_STACK(s)` – Stack-based encrypted string with auto-cleanup on scope exit
- `OEP_WSTR(s)` – Wide string (wchar_t) encryption

### String Hashing

- `OEP_HASH(s)` – Compile-time FNV-1a hash of string (case-sensitive, for function names)
- `OEP_HASH_CI(s)` – Compile-time case-insensitive hash (for module names)
- `OEP_HASH_WIDE(s)` – Compile-time hash of wide string
- `OEP::hash::fnv1a_runtime(str)` – Runtime hash of string
- `OEP::hash::fnv1a_runtime_ci(str)` – Case-insensitive runtime hash

### Value Obfuscation

- `OEP_INT(x)` – Obfuscated integer/numeric value
- `OEP_MBA(x)` – MBA (Mixed Boolean Arithmetic) obfuscated value
- `OEP_CONST(x)` – Encrypted compile-time constant
- `OEP_ADD(a, b)` – Obfuscated addition using MBA
- `OEP_SUB(a, b)` – Obfuscated subtraction using MBA
- `OEP_AND(a, b)` – Obfuscated bitwise AND using MBA
- `OEP_OR(a, b)` – Obfuscated bitwise OR using MBA

### Obfuscated Comparisons

- `OEP_EQ(a, b)` – Obfuscated equality (a == b)
- `OEP_NE(a, b)` – Obfuscated not-equals (a != b)
- `OEP_LT(a, b)` – Obfuscated less-than (a < b)
- `OEP_GT(a, b)` – Obfuscated greater-than (a > b)
- `OEP_LE(a, b)` – Obfuscated less-or-equal (a <= b)
- `OEP_GE(a, b)` – Obfuscated greater-or-equal (a >= b)

### Boolean Obfuscation

- `OEP_TRUE` – Obfuscated true using opaque predicates
- `OEP_FALSE` – Obfuscated false using opaque predicates
- `OEP_BOOL(expr)` – Obfuscates any boolean expression

### Data Hiding

- `OEP_SCATTER(x)` – Scatters data across heap allocations
- `OEP_POLY(x)` – Polymorphic value that mutates internally

### Control Flow

- `OEP_IF(expr)` – Obfuscated if with opaque predicates
- `OEP_ELSE` – Obfuscated else clause
- `OEP_BRANCH(cond)` – Indirect branching with obfuscation
- `OEP_FLATTEN(func, ...)` – Flattens control flow via state machine
- `OEP_JUNK()` – Insert junk computation
- `OEP_JUNK_FLOW()` – Insert junk with fake control flow

### Function Protection

- `OEP_CALL(func)` – Obfuscates function pointer with multi-layer encryption
- `OEP_SPOOF_CALL(func)` – Call with spoofed return address

### Import Hiding

- `OEP_IMPORT(mod, func)` – Resolve function without import table
- `OEP::imports::getModuleBase(hash)` – Get module base by hash
- `OEP::imports::getProcAddress(mod, hash)` – Get function by hash

### Direct Syscalls

- `OEP_SYSCALL_NUMBER(func)` – Get syscall number for ntdll function
- `OEP::syscall::getSyscallNumber(hash)` – Get syscall by function hash

### Anti-Debugging

- `OEP_ANTI_DEBUG()` – Crashes if debugger detected
- `OEP_CHECK_ANALYSIS()` – Advanced anti-analysis check
- `OEP_INLINE_CHECK()` – Inline anti-debug check
- `OEP::anti_debug::is_debugger_present()` – Basic debugger detection
- `OEP::anti_debug::comprehensive_check()` – Multi-layer detection

### Anti-VM/Sandbox

- `OEP_ANTI_VM()` – Crashes if VM/sandbox detected
- `OEP_CHECK_VM()` – Returns true if VM/sandbox detected
- `OEP::anti_debug::anti_vm::comprehensive_check()` – Full VM/sandbox detection
- `OEP::anti_debug::anti_vm::is_hypervisor_present()` – Hypervisor detection
- `OEP::anti_debug::anti_vm::detect_vm_vendor()` – VM vendor detection
- `OEP::anti_debug::anti_vm::detect_sandbox_dlls()` – Sandbox DLL detection

### Integrity Verification

- `OEP_DETECT_HOOK(func)` – Check if function is hooked
- `OEP_INTEGRITY_CHECK(func, size)` – Wrap function with integrity checking
- `OEP::integrity::computeHash(data, size)` – Compute hash of memory
- `OEP::integrity::detectHook(func)` – Check for hook patterns
- `OEP::integrity::verifyFunctions(...)` – Verify multiple functions

### Random Number Generation

- `OEP_RANDOM_CT()` – Compile-time random value (unique per build)
- `OEP_RAND_CT(min, max)` – Compile-time random in range
- `OEP_RANDOM_RT()` – Runtime random value (unique per execution)
- `OEP_RAND_RT(min, max)` – Runtime random in range

### Template Classes

- `OEP::obfuscated_value<T>` – Generic value obfuscation
- `OEP::mba_obfuscated<T>` – MBA-based obfuscation
- `OEP::bool_obfuscation::obfuscated_bool` – Multi-byte boolean storage
- `OEP::data_hiding::scattered_value<T, Chunks>` – Data scattering
- `OEP::data_hiding::polymorphic_value<T>` – Polymorphic value
- `OEP::obfuscated_call<Func>` – Function pointer obfuscation
- `OEP::metamorphic::metamorphic_function<Func>` – Metamorphic wrapper
- `OEP::constants::runtime_constant<T>` – Runtime-keyed constant
- `OEP::integrity::integrity_checked<Func>` – Integrity-checked function


***

---
