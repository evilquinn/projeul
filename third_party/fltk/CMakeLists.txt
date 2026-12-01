
message("<fltk>")

FetchContent_Declare(
    fltk
    GIT_REPOSITORY  https://github.com/fltk/fltk.git
    GIT_TAG         a9b1113516ffd15fc7602a6d425a317df30f4720 # v1.4.5
    OVERRIDE_FIND_PACKAGE
)

# Crucial: Disable examples, tests, docs to avoid configure/build noise
set(BUILD_TESTING     OFF CACHE BOOL "" FORCE)
set(FLTK_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(FLTK_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(FLTK_BUILD_DOCS     OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(fltk)

message("</fltk>")
