add_library(T40_headers INTERFACE)
target_include_directories(T40_headers INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_training_example(T40 examples/window_demo.cpp)
target_link_libraries(T40_examples_window_demo PRIVATE T40_headers)

if(CPPTRAINING_TESTS)
  add_training_test(T40 window_test tests/window_test.cpp)
  target_link_libraries(T40_window_test PRIVATE T40_headers)

  add_training_test(T40 mock_sensor_test tests/mock_sensor_test.cpp)
  target_link_libraries(T40_mock_sensor_test PRIVATE T40_headers)
endif()
