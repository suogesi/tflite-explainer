cmake_minimum_required(VERSION 4.4.1)
project(scanner)

set(CMAKE_C_STANDARD 11)

add_executable(scanner)
target_sources(scanner PRIVATE
    "src/builtin_options.c"
    "src/explainer.c"
    "src/field.c"
    "src/main.c"
    "src/scanner.c"
    "src/utils.c"
)
