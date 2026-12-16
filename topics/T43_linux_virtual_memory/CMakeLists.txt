if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_training_example(T43 examples/proc_memory.cpp)
  add_training_example(T43 solutions/parse_rss.cpp)
endif()
