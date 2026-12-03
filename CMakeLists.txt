cmake_minimum_required(VERSION 4.4.1)
project(scanner)

set(CMAKE_C_STANDARD 11)

add_executable(scanner)
target_sources(scanner PRIVATE
    "src/field.c"
    "src/main.c"
    "src/utils.c"
)
