
add_compile_options(-Wno-error)

add_executable( hello_world hello_world.cpp )
target_link_libraries( hello_world ncurses )

add_executable( init_example init_example.cpp )
target_link_libraries( init_example ncurses )

add_executable( printw_example printw_example.cpp )
target_link_libraries( printw_example ncursesw )

add_executable( scanw_example scanw_example.cpp )
target_link_libraries( scanw_example ncursesw )

add_executable( attributes_example attributes_example.cpp )
target_link_libraries( attributes_example ncursesw )

add_executable( chgat_example chgat_example.cpp )
target_link_libraries( chgat_example ncursesw )

add_executable( window_border_example window_border_example.cpp )
target_link_libraries( window_border_example ncursesw )

add_executable( more_border_example more_border_example.cpp )
target_link_libraries( more_border_example ncursesw )

add_executable( menu_mouse_example menu_mouse_example.cpp )
target_link_libraries( menu_mouse_example ncursesw )

