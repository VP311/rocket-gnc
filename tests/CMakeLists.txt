add_executable(test_linalg test_linalg.c)
target_link_libraries(test_linalg PRIVATE rocket_gnc_lib)
add_test(NAME test_linalg COMMAND test_linalg)
