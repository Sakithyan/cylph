# A separate project that uses an installed Cylph.
# The CI builds it to check that the installation works.
cmake_minimum_required(VERSION 3.20)
project(cylph_installed_example LANGUAGES C)

find_package(cylph 0.1 REQUIRED)

add_executable(my_program main.c)
target_link_libraries(my_program PRIVATE cylph::cylph)

enable_testing()
add_test(NAME my_program COMMAND my_program)
