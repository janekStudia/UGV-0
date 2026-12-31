cmake_minimum_required(VERSION 3.22)
project(ugv_unit_tests C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(unity STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/unity/unity.c
)

target_include_directories(unity PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/unity
)

# use third argument if you don't include the c file directly in test_.c file
function(add_unity_test target_name test_file)
    add_executable(${target_name}
        ${CMAKE_CURRENT_SOURCE_DIR}/${test_file}
        ${ARGN}
    )

    target_link_libraries(${target_name} PRIVATE unity)

    target_include_directories(${target_name} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/mocks
        ${CMAKE_CURRENT_SOURCE_DIR}/../App/Inc
    )

    # target_compile_definitions(${target_name} PRIVATE
    #     UNIT_TEST
    # )

    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra -Werror)
    endif()

    add_test(NAME ${target_name} COMMAND ${target_name})
endfunction()

enable_testing()

add_unity_test(test_control test_control.c)
add_unity_test(test_soc test_soc.c)