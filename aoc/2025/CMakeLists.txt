
add_compile_definitions(PROJEUL_AOC_PATH="${CMAKE_CURRENT_SOURCE_DIR}")

add_executable ( aoc_2025_01_1 01_1.cpp )
add_executable ( aoc_2025_02_1 02_1.cpp )
add_executable ( aoc_2025_03_1 03_1.cpp )
add_executable ( aoc_2025_04_1 04_1.cpp )
add_executable ( aoc_2025_05_1 05_1.cpp )
add_executable ( aoc_2025_06_1 06_1.cpp )
target_link_libraries(aoc_2025_06_1 PRIVATE Boost::algorithm)
add_executable ( aoc_2025_07_1 07_1.cpp )
add_executable ( aoc_2025_08_1 08_1.cpp )
add_executable ( aoc_2025_09_1 09_1.cpp )
add_executable ( aoc_2025_10_1 10_1.cpp )
target_link_libraries(aoc_2025_10_1 PRIVATE Boost::algorithm)
add_executable ( aoc_2025_11_1 11_1.cpp )
target_link_libraries(aoc_2025_11_1 PRIVATE Boost::algorithm)
add_executable ( aoc_2025_12_1 12_1.cpp )

