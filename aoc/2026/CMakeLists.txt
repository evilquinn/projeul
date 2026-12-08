
add_compile_definitions(PROJEUL_AOC_PATH="${CMAKE_CURRENT_SOURCE_DIR}")

add_executable ( aoc_2026_01_1 01_1.cpp )
add_executable ( aoc_2026_02_1 02_1.cpp )
add_executable ( aoc_2026_03_1 03_1.cpp )
add_executable ( aoc_2026_04_1 04_1.cpp )
add_executable ( aoc_2026_05_1 05_1.cpp )
target_link_libraries(aoc_2026_05_1 PRIVATE Boost::lexical_cast)
add_executable ( aoc_2026_06_1 06_1.cpp )
add_executable ( aoc_2026_07_1 07_1.cpp )
target_link_libraries(aoc_2026_07_1 PRIVATE Boost::lexical_cast)
add_executable ( aoc_2026_08_1 08_1.cpp )

#target_compile_options(aoc_2026_08_1 PRIVATE -fsanitize=address)
#target_link_options(aoc_2026_08_1 PRIVATE -fsanitize=address)