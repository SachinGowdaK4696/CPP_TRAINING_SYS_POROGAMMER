add_training_example(T04 examples/macros_and_linkage.cpp)
add_training_program(T04 odr_demo
  examples/odr_main.cpp
  examples/odr_a.cpp
  examples/odr_b.cpp)
target_include_directories(T04_odr_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/examples)

add_training_example(T04 solutions/inline_header_user.cpp)
target_include_directories(T04_solutions_inline_header_user PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/solutions)
