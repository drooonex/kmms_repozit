add_library(sort_library SHARED sort.cpp)
target_include_directories(sort_library PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(sort_library PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
