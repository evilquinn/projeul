
add_executable ( rlpoc rlpoc.cpp )
target_link_libraries ( rlpoc readline
                              ncurses
                              pthread )


add_executable(fileman fileman.cpp)
target_compile_options(fileman PRIVATE -Wno-error)
target_link_libraries(fileman PRIVATE readline)
