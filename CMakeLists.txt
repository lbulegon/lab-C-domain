cmake_minimum_required(VERSION 3.16)
project(lab_c_domain C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(lab-c-domain
    src/main.c
    src/validator.c
    src/dns.c
    src/whois.c
    src/cache.c
    src/http.c
    src/domain_service.c
)

target_include_directories(lab-c-domain PRIVATE include)

if(WIN32)
    target_link_libraries(lab-c-domain ws2_32)
    target_compile_definitions(lab-c-domain PRIVATE _WIN32_WINNT=0x0601)
else()
    target_link_libraries(lab-c-domain pthread)
endif()

add_executable(test_validator tests/test_validator.c src/validator.c)
target_include_directories(test_validator PRIVATE include)
enable_testing()
add_test(NAME validator COMMAND test_validator)
