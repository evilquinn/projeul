
add_executable(fltk_poc fltk_poc.cpp)
target_link_libraries(fltk_poc PRIVATE fmt::fmt fltk::fltk Boost::asio)

add_executable(fltk_button_grid fltk_button_grid.cpp)
target_link_libraries(fltk_button_grid PRIVATE fmt::fmt fltk::fltk Boost::asio)

