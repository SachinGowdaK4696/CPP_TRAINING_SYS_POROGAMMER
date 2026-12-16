if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_training_example(T48 examples/count_fds.cpp)
  add_training_example(T48 solutions/close_on_every_path.cpp)
endif()
