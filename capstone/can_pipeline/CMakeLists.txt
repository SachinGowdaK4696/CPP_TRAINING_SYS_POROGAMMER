add_training_program(capstone can_pipeline src/main.cpp)
target_include_directories(capstone_can_pipeline PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(capstone_can_pipeline PRIVATE training_threads)

if(CPPTRAINING_TESTS)
  add_training_test(capstone decoder_test tests/decoder_test.cpp)
  target_include_directories(capstone_decoder_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

  add_training_test(capstone queue_test tests/queue_test.cpp)
  target_include_directories(capstone_queue_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_link_libraries(capstone_queue_test PRIVATE training_threads)
endif()
