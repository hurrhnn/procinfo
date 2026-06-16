# create program target
add_executable(program program.c)
target_include_directories(program PUBLIC ${CMAKE_SOURCE_DIR}/include)
