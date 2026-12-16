cmake_minimum_required(VERSION 3.16)
project(CPPTraining LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

option(CPPTRAINING_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(CPPTRAINING_TESTS "Build Google Test targets (T40 and the capstone)" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(TrainingTargets)

enable_testing()

set(CPPTRAINING_TOPICS
  T01_language_fundamentals
  T02_pointers_and_references
  T03_conversions_and_bit_operations
  T04_compilation_fundamentals
  T05_classes_and_initialization
  T06_inheritance_and_polymorphism
  T07_raii
  T08_rule_of_three_five_zero
  T09_move_semantics
  T10_forwarding_and_type_deduction
  T11_smart_pointers
  T12_memory_layout_and_lifetime
  T13_memory_allocation_strategies
  T14_stl_sequence_containers
  T15_stl_associative_containers
  T16_stl_algorithms_and_iterators
  T17_lambdas_and_callables
  T18_modern_syntax
  T19_modern_utility_types
  T20_templates_and_specialization
  T21_advanced_generic_programming
  T22_compile_time_programming
  T23_static_polymorphism_and_type_erasure
  T24_error_handling
  T25_threads_and_synchronization
  T26_asynchronous_programming
  T27_memory_model_and_atomics
  T28_concurrent_data_structures
  T29_compiler_linker_abi
  T30_performance_engineering
  T31_software_architecture
  T32_design_patterns
  T33_embedded_hardware
  T34_rtos_and_realtime
  T35_linux_system_programming
  T36_automotive_communication
  T39_safety_and_secure_coding
  T40_testing_and_debugging
  T41_build_and_quality_tooling
  T43_linux_virtual_memory
  T44_process_lifecycle
  T45_robust_io
  T46_local_ipc
  T47_tcp_and_scalable_io
  T48_production_troubleshooting
  T49_kernel_concepts_and_loader
  T50_lead_design_and_leadership
)

foreach(topic ${CPPTRAINING_TOPICS})
  add_subdirectory(topics/${topic})
endforeach()

add_subdirectory(capstone/can_pipeline)
