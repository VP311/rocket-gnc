add_library(rocket_gnc_lib STATIC
    linalg.c
)
target_include_directories(rocket_gnc_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

add_executable(rocket_gnc main.c)
target_link_libraries(rocket_gnc PRIVATE rocket_gnc_lib)
