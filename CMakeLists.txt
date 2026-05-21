cmake_minimum_required(VERSION 3.14)
project(StudentManagementSystem)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

# Fetch xlnt (library for Excel)
FetchContent_Declare(
  xlnt
  GIT_REPOSITORY https://github.com/tfussell/xlnt.git
  GIT_TAG v1.5.0
)
FetchContent_MakeAvailable(xlnt)

# Fetch tabulate (library for tables)
FetchContent_Declare(
  tabulate
  GIT_REPOSITORY https://github.com/p-ranav/tabulate.git
  GIT_TAG master
)
FetchContent_MakeAvailable(tabulate)

# Include headers folder
include_directories(include)

# All source files
add_executable(StudentManagementSystem
    main.cpp
    src/Student.cpp
    src/User.cpp
    src/AuthManager.cpp
    src/ExcelUtils.cpp
    src/MenuUtils.cpp
    src/StudentUtils.cpp
)

# Link libraries
target_link_libraries(StudentManagementSystem PRIVATE xlnt tabulate)