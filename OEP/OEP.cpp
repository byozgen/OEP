#include <iostream>
#include <string>
#include <array>
#include "OEP.hpp"

int simple_add(int a, int b) {
    return a + b;
}

// metamorphic demo
int simple_add_v2(int a, int b) {
    return (a + b);
}

int calculate_something(int value) {
    return value * 2 + 10;
}

struct secret_data {
    int user_id;
    int access_level;
    int session_token;
};

int main() {

    std::cout << "String Encryption for Demo" << std::endl;

    const char* encrypted_msg = OEP_STR("this string is encrypted at compile-time..");
    std::cout << "   encrypted: " << encrypted_msg << std::endl;

    const char* another_msg = OEP_STR("each execution has different runtime keys");
    std::cout << "   runtime entropy: " << another_msg << std::endl << std::endl;


    std::cout << "Enhanced String Encryption Demo" << std::endl;

    const char* layered_msg = OEP_STR_LAYERED("triple-layer encrypted string with polymorphic decryption!");
    std::cout << "   layered encryption: " << layered_msg << std::endl;

    {
        auto stack_msg = OEP_STR_STACK("this string auto-clears when leaving scope");
        std::cout << "   stack-based encryption: " << stack_msg.get() << std::endl;
        std::cout << "   (buffer will be overwritten with random data on scope exit)" << std::endl;
    }

    std::cout << std::endl;



    std::cout << "Anti-Debug Protection Demo" << std::endl;
    std::cout << "   checking for debuggers and analysis tools..." << std::endl;

    bool any_detected = false;

    if (OEP::anti_debug::is_debugger_present()) {
        std::cout << "   WARNING: basic debugger detected!" << std::endl;
        any_detected = true;
    }
    else {
        std::cout << "   basic debugger check: clean" << std::endl;
    }

    if (OEP::anti_debug::has_hardware_breakpoints()) {
        std::cout << "   WARNING: hardware breakpoints detected!" << std::endl;
        any_detected = true;
    }
    else {
        std::cout << "   hardware breakpoint check: clean" << std::endl;
    }

    if (OEP::anti_debug::advanced::detect_hiding_tools()) {
        std::cout << "   WARNING: anti-anti-debug tools detected!" << std::endl;
        any_detected = true;
    }
    else {
        std::cout << "   hiding tools check: clean" << std::endl;
    }

    if (OEP::anti_debug::advanced::suspicious_parent_process()) {
        std::cout << "   WARNING: suspicious parent process!" << std::endl;
        any_detected = true;
    }
    else {
        std::cout << "   parent process check: clean" << std::endl;
    }

    // OEP_ANTI_DEBUG(); //if debugger detected (commented out for demo)

    if (any_detected) {
        std::cout << "   NOTE: in production, OEP_ANTI_DEBUG() would crash here" << std::endl;
    }

    std::cout << std::endl;

    std::cout << "Value Obfuscation for Demo" << std::endl;

    auto obfuscated_number = OEP_INT(42);
    std::cout << "   obfuscated value (multi-layer): " << obfuscated_number.get() << std::endl;

    // MBA (mixed boolean arithmetic) obfuscation
    auto mba_number = OEP_MBA(1337);
    std::cout << "   MBA obfuscated value: " << mba_number.get() << std::endl;

    auto poly_value = OEP_POLY(12345);
    std::cout << "   polymorphic value: " << static_cast<int>(poly_value) << std::endl;

    //scattered across memory - prevents memory dumping
    secret_data my_data = { 1001, 5, static_cast<int>(0xDEADBEEF) };
    auto scattered = OEP_SCATTER(my_data);
    secret_data retrieved = scattered.get();
    std::cout << "   scattered data recovered - user_id: " << retrieved.user_id << std::endl;

    std::cout << std::endl;


    std::cout << "Boolean Obfuscation for Demo" << std::endl;

    std::cout << "   test for OEP_TRUE: ";
    if (OEP_TRUE) {
        std::cout << "always executes (correct)" << std::endl;
    }
    else {
        std::cout << "ERROR - should not happen" << std::endl;
    }

    std::cout << "   test for OEP_FALSE: ";
    if (OEP_FALSE) {
        std::cout << "ERROR - should not happen" << std::endl;
    }
    else {
        std::cout << "never executes true branch (correct)" << std::endl;
    }

    int test_x = 50;
    int test_y = 100;
    bool obf_result = OEP_BOOL(test_x < test_y);
    std::cout << "   OEP_BOOL(50 < 100) = " << (obf_result ? "true" : "false") << " (expected: true)" << std::endl;

    bool obf_result2 = OEP_BOOL(test_x > test_y);
    std::cout << "   OEP_BOOL(50 > 100) = " << (obf_result2 ? "true" : "false") << " (expected: false)" << std::endl;


    OEP::bool_obfuscation::obfuscated_bool license_flag(true);
    std::cout << "   obfuscated_bool(true).get() = " << (license_flag.get() ? "true" : "false") << std::endl;

    license_flag = false;
    std::cout << "   after setting to false: " << (license_flag.get() ? "true" : "false") << std::endl;

    // demonstrate logical operators
    OEP::bool_obfuscation::obfuscated_bool flag_a(true);
    OEP::bool_obfuscation::obfuscated_bool flag_b(false);
    std::cout << "   !obfuscated_bool(true) = " << ((!flag_a).get() ? "true" : "false") << " (expected: false)" << std::endl;
    std::cout << "   obfuscated_bool(true) && false = " << ((flag_a && false).get() ? "true" : "false") << " (expected: false)" << std::endl;
    std::cout << "   obfuscated_bool(false) || true = " << ((flag_b || true).get() ? "true" : "false") << " (expected: true)" << std::endl;

    std::cout << "   (booleans stored as multi-byte patterns, not simple 0/1)" << std::endl;

    std::cout << std::endl;

    std::cout << "Mixed Boolean Arithmetic for Demo" << std::endl;

    // demonstrate MBA transformations (normally hidden inside obfuscation)
    using namespace OEP::mba;

    int val1 = 100;
    int val2 = 50;

    // MBA addition: (x ^ y) + 2 * (x & y)
    int mba_add_result = add_mba(val1, val2);
    std::cout << "   MBA add(100, 50) = " << mba_add_result << " (expected: 150)" << std::endl;

    // MBA subtraction: (x ^ y) - 2 * (~x & y)
    int mba_sub_result = sub_mba(val1, val2);
    std::cout << "   MBA sub(100, 50) = " << mba_sub_result << " (expected: 50)" << std::endl;

    // MBA negation: ~x + 1
    int mba_neg_result = neg_mba(42);
    std::cout << "   MBA neg(42) = " << mba_neg_result << " (expected: -42)" << std::endl;

    std::cout << "   (these transformations hide arithmetic from static analysis)" << std::endl;

    std::cout << std::endl;


    std::cout << "Control Flow Obfuscation for Demo" << std::endl;

    auto test_value_obf = OEP_INT(100);
    int test_value = test_value_obf.get();

    OEP_IF(test_value > 50) {
        std::cout << "   obfuscated if: value is greater than 50" << std::endl;
    } OEP_ELSE{
        std::cout << "   obfuscated else: this shouldn't execute" << std::endl;
    }

        OEP_BRANCH(test_value == 100) {
        std::cout << "   obfuscated branch: value equals 100" << std::endl;
    }

    std::cout << std::endl;


    std::cout << "Control Flow Flattening for Demo" << std::endl;


    auto flattened_result = OEP_FLATTEN(calculate_something, 15);
    std::cout << "   flattened function result: " << flattened_result << std::endl;
    std::cout << "   (in IDA: this will show complex state machine)" << std::endl;

    std::cout << std::endl;


    std::cout << "Function Pointer Obfuscation for Demo" << std::endl;


    auto obfuscated_func = OEP_CALL(simple_add);
    int func_result = obfuscated_func(15, 27);
    std::cout << "   obfuscated function call result: " << func_result << std::endl;
    std::cout << "   (function pointer is encrypted and includes anti-debug)" << std::endl;

    std::cout << std::endl;


    std::cout << "Metamorphic Function for Demo" << std::endl;


    OEP::metamorphic::metamorphic_function<int(int, int)> meta_add({ simple_add, simple_add_v2 });

    std::cout << "   calling metamorphic function 5 times:" << std::endl;
    for (int i = 0; i < 5; i++) {
        int result = meta_add(10, 20);
        std::cout << "     call " << (i + 1) << ": result = " << result << std::endl;
    }
    std::cout << "   (implementation switches between calls, confuses analysis)" << std::endl;

    std::cout << std::endl;


    std::cout << "Comprehensive Protection for Demo" << std::endl;
    std::cout << "    combining multiple protection layers..." << std::endl;


    auto secret_key_obf = OEP_MBA(0x1337);  // MBA obfuscated value
    int secret_key = secret_key_obf.get();

    OEP_IF(secret_key != 0) {
        // note: OEP_CHECK_ANALYSIS() would crash if debugger detected (commented for demo)
        // OEP_CHECK_ANALYSIS();

        // transform the key using obfuscated operations
        auto xor_part = OEP_INT(secret_key ^ 0xDEAD);
        auto add_part = OEP_MBA(0xBEEF);
        int transformed_key = xor_part.get() + add_part.get();

        std::cout << "    " << OEP_STR_LAYERED("protected computation result: ") << transformed_key << std::endl;
        std::cout << "    " << OEP_STR_LAYERED("(OEP_CHECK_ANALYSIS would protect this in production)") << std::endl;
    } OEP_ELSE{
        std::cout << "    " << OEP_STR("unexpected code path") << std::endl;
    }

    std::cout << std::endl;


    std::cout << "Advanced Anti-Debug Techniques" << std::endl;
    std::cout << "    running comprehensive analysis detection..." << std::endl;


    if (OEP::anti_debug::advanced::kernel_debugger_present()) {
        std::cout << "    ALERT: kernel debugger detected!" << std::endl;
    }
    else {
        std::cout << "    kernel debugger: not detected" << std::endl;
    }

    // timing check can have false positives, so it's disabled in comprehensive_check
    if (OEP::anti_debug::advanced::advanced_timing_check()) {
        std::cout << "    INFO: timing discrepancy detected (may be false positive)" << std::endl;
    }
    else {
        std::cout << "    timing analysis: clean" << std::endl;
    }

    if (OEP::anti_debug::advanced::detect_debugger_artifacts()) {
        std::cout << "    INFO: debugger artifacts found in registry" << std::endl;
    }
    else {
        std::cout << "    registry artifacts: clean" << std::endl;
    }

    // show comprehensive check result without crashing
    if (OEP::anti_debug::comprehensive_check()) {
        std::cout << "    COMPREHENSIVE: debugger detected (OEP_ANTI_DEBUG would crash)" << std::endl;
    }
    else {
        std::cout << "    COMPREHENSIVE: all checks passed" << std::endl;
    }

    std::cout << std::endl;


    std::cout << "Wide String Encryption for Demo" << std::endl;

    const wchar_t* wide_msg = OEP_WSTR(L"this is an encrypted wide string!");
    std::wcout << L"   encrypted wide string: " << wide_msg << std::endl;

    std::cout << std::endl;


    std::cout << "Compile-Time String Hashing for Demo" << std::endl;

    // compile-time hash - computed at build time
    constexpr uint32_t kernel32_hash = OEP_HASH("kernel32.dll");
    constexpr uint32_t ntdll_hash = OEP_HASH("ntdll.dll");

    std::cout << "   hash of 'kernel32.dll': 0x" << std::hex << kernel32_hash << std::dec << std::endl;
    std::cout << "   hash of 'ntdll.dll': 0x" << std::hex << ntdll_hash << std::dec << std::endl;

    // runtime hash comparison
    const char* test_str = "kernel32.dll";
    uint32_t runtime_hash = OEP::hash::fnv1a_runtime(test_str);
    std::cout << "   runtime hash matches compile-time: " << (runtime_hash == kernel32_hash ? "yes" : "no") << std::endl;

    std::cout << std::endl;


    std::cout << "Import Hiding for Demo" << std::endl;
    std::cout << "   resolving APIs without import table..." << std::endl;


    void* ntdll_base = OEP::imports::getModuleBase(OEP_HASH_CI("ntdll.dll"));
    std::cout << "   ntdll.dll base: 0x" << std::hex << reinterpret_cast<uintptr_t>(ntdll_base) << std::dec << std::endl;

    void* k32_base = OEP::imports::getModuleBase(OEP_HASH_CI("kernel32.dll"));
    std::cout << "   kernel32.dll base: 0x" << std::hex << reinterpret_cast<uintptr_t>(k32_base) << std::dec << std::endl;

    if (ntdll_base) {
        void* nt_close = OEP::imports::getProcAddress(ntdll_base, OEP_HASH("NtClose"));
        std::cout << "   NtClose address: 0x" << std::hex << reinterpret_cast<uintptr_t>(nt_close) << std::dec << std::endl;
    }

    std::cout << "   (these functions are not in the import table!)" << std::endl;

    std::cout << std::endl;


    std::cout << "Direct Syscall for Demo" << std::endl;

    uint32_t syscall_NtClose = OEP_SYSCALL_NUMBER(NtClose);
    uint32_t syscall_NtQueryInformationProcess = OEP_SYSCALL_NUMBER(NtQueryInformationProcess);

    std::cout << "   NtClose syscall number: 0x" << std::hex << syscall_NtClose << std::dec << std::endl;
    std::cout << "   NtQueryInformationProcess syscall number: 0x" << std::hex << syscall_NtQueryInformationProcess << std::dec << std::endl;
    std::cout << "   (syscall numbers are OS version dependent)" << std::endl;

    std::cout << std::endl;


    std::cout << "Anti-VM/Sandbox Detection for Demo" << std::endl;
    std::cout << "   running VM/sandbox detection checks..." << std::endl;

    if (OEP::anti_debug::anti_vm::is_hypervisor_present()) {
        std::cout << "   INFO: hypervisor detected" << std::endl;
    }
    else {
        std::cout << "   hypervisor check: clean" << std::endl;
    }

    if (OEP::anti_debug::anti_vm::detect_vm_vendor()) {
        std::cout << "   INFO: VM vendor signature detected" << std::endl;
    }
    else {
        std::cout << "   VM vendor check: clean" << std::endl;
    }

    if (OEP::anti_debug::anti_vm::detect_low_resources()) {
        std::cout << "   INFO: low resources detected (possible sandbox)" << std::endl;
    }
    else {
        std::cout << "   resource check: clean" << std::endl;
    }

    if (OEP::anti_debug::anti_vm::detect_sandbox_dlls()) {
        std::cout << "   INFO: sandbox DLLs detected" << std::endl;
    }
    else {
        std::cout << "   sandbox DLL check: clean" << std::endl;
    }

    if (OEP_CHECK_VM()) {
        std::cout << "   COMPREHENSIVE: VM/sandbox detected (OEP_ANTI_VM would crash)" << std::endl;
    }
    else {
        std::cout << "   COMPREHENSIVE: all VM/sandbox checks passed" << std::endl;
    }

    std::cout << std::endl;


    std::cout << "Obfuscated Comparisons for Demo" << std::endl;

    int cmp_a = 42;
    int cmp_b = 42;
    int cmp_c = 100;

    std::cout << "   OEP_EQ(42, 42) = " << (OEP_EQ(cmp_a, cmp_b) ? "true" : "false") << " (expected: true)" << std::endl;
    std::cout << "   OEP_NE(42, 100) = " << (OEP_NE(cmp_a, cmp_c) ? "true" : "false") << " (expected: true)" << std::endl;
    std::cout << "   OEP_LT(42, 100) = " << (OEP_LT(cmp_a, cmp_c) ? "true" : "false") << " (expected: true)" << std::endl;
    std::cout << "   OEP_GT(100, 42) = " << (OEP_GT(cmp_c, cmp_a) ? "true" : "false") << " (expected: true)" << std::endl;
    std::cout << "   OEP_LE(42, 42) = " << (OEP_LE(cmp_a, cmp_b) ? "true" : "false") << " (expected: true)" << std::endl;
    std::cout << "   OEP_GE(100, 42) = " << (OEP_GE(cmp_c, cmp_a) ? "true" : "false") << " (expected: true)" << std::endl;
    std::cout << "   (comparisons use MBA and XOR to hide the actual operation)" << std::endl;

    std::cout << std::endl;


    std::cout << "Encrypted Constants for Demo" << std::endl;

    // compile-time encrypted constant
    int encrypted_magic = OEP_CONST(0xDEADBEEF);
    std::cout << "   OEP_CONST(0xDEADBEEF) = 0x" << std::hex << encrypted_magic << std::dec << std::endl;

    int encrypted_value = OEP_CONST(12345);
    std::cout << "   OEP_CONST(12345) = " << encrypted_value << std::endl;

    // runtime constant (different key each execution)
    OEP::constants::runtime_constant<int> rt_const(9999);
    std::cout << "   runtime_constant(9999) = " << rt_const.get() << std::endl;
    std::cout << "   (constants are XOR-encrypted and decrypted at runtime)" << std::endl;

    std::cout << std::endl;


    std::cout << "Junk Code Insertion for Demo" << std::endl;

    std::cout << "   inserting junk computation..." << std::endl;
    OEP_JUNK();
    std::cout << "   junk computation complete" << std::endl;

    std::cout << "   inserting junk control flow..." << std::endl;
    OEP_JUNK_FLOW();
    std::cout << "   junk control flow complete" << std::endl;

    std::cout << "   (junk code confuses decompilers and increases entropy)" << std::endl;

    std::cout << std::endl;


    std::cout << "Return Address Spoofing for Demo" << std::endl;

    void* ret_gadget = OEP::spoof::getRetGadget();
    std::cout << "   found ret gadget at: 0x" << std::hex << reinterpret_cast<uintptr_t>(ret_gadget) << std::dec << std::endl;
    std::cout << "   (can be used to spoof return addresses in call stacks)" << std::endl;

    std::cout << std::endl;


    std::cout << "Integrity Verification for Demo" << std::endl;

    // check if our own functions are hooked
    bool simple_add_hooked = OEP_DETECT_HOOK(simple_add);
    std::cout << "   simple_add hook check: " << (simple_add_hooked ? "HOOKED!" : "clean") << std::endl;

    // compute hash of function
    uint32_t func_hash = OEP::integrity::computeHash(
        reinterpret_cast<const void*>(&simple_add), 32);
    std::cout << "   simple_add code hash: 0x" << std::hex << func_hash << std::dec << std::endl;

    // verify multiple functions at once
    bool all_clean = OEP::integrity::verifyFunctions(&simple_add, &simple_add_v2);
    std::cout << "   all functions clean: " << (all_clean ? "yes" : "NO - hooks detected!") << std::endl;


    std::cout << std::endl;
    std::cout << "=== DEMO COMPLETE ===" << std::endl;
    std::cout << std::endl;


    std::cout << OEP_STR("press enter to exit (encrypted)...") << std::endl;
    std::cin.get();

    // obfuscated return value
    return OEP_MBA(0);
}

// ==================================================================
// KERNEL MODE EXAMPLE
// ==================================================================
// 
 //#include <ntddk.h>
 //#include "OEP.hpp"  // auto-detects kernel mode via _NTDDK_

 //NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
 //    UNREFERENCED_PARAMETER(RegistryPath);

 //    constexpr uint32_t nt_close_hash = OEP_HASH("NtClose");
 //    constexpr uint32_t ntoskrnl_hash = OEP_HASH_CI("ntoskrnl.exe");
 //    DbgPrint("NtClose hash: 0x%X\n", nt_close_hash);
 //    DbgPrint("ntoskrnl hash: 0x%X\n", ntoskrnl_hash);


 //    const char* func_name = "NtClose";
 //    uint32_t runtime_hash = OEP::hash::fnv1a_runtime(func_name);
 //    if (runtime_hash == nt_close_hash) {
 //        DbgPrint("Hash match!\n");
 //    }


 //    constexpr uint32_t build_key = OEP_RANDOM_CT();
 //    constexpr int random_index = OEP_RAND_CT(0, 255);
 //    DbgPrint("Build key: 0x%X, Random index: %d\n", build_key, random_index);

 //    uint64_t runtime_key = OEP_RANDOM_RT();
 //    uint64_t random_value = OEP_RAND_RT(1000, 9999);
 //    DbgPrint("Runtime key: 0x%llX, Random value: %llu\n", runtime_key, random_value);


 //    if (OEP::anti_debug::is_debugger_present()) {
 //        DbgPrint("Kernel debugger detected!\n");
 //    }

 //    // hardware breakpoint detection via debug registers (DR0-DR3)
 //    if (OEP::anti_debug::has_hardware_breakpoints()) {
 //        DbgPrint("Hardware breakpoints detected!\n");
 //    }

 //    // timing check for single-stepping
 //    bool suspicious = OEP::anti_debug::timing_check([]() {
 //        volatile int x = 0;
 //        for (int i = 0; i < 100; i++) x += i;
 //    }, 50000);
 //    if (suspicious) {
 //        DbgPrint("Suspicious timing detected!\n");
 //    }

 //    // comprehensive check (combines all)
 //    if (OEP::anti_debug::comprehensive_check()) {
 //        DbgPrint("Analysis detected - crashing!\n");
 //        KeBugCheckEx(0xDEAD, 0, 0, 0, 0);
 //    }


 //    DriverObject->DriverUnload = [](PDRIVER_OBJECT) {
 //        DbgPrint("Driver unloading\n");
 //    };

 //    return STATUS_SUCCESS;
 //}