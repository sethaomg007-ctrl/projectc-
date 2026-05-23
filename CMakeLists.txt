cmake_minimum_required(VERSION 3.14)
project(StudentManagementSystem)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

# Fetch xlnt
FetchContent_Declare(
  xlnt
  GIT_REPOSITORY https://github.com/tfussell/xlnt.git
  GIT_TAG master
)
FetchContent_MakeAvailable(xlnt)

# ── Patch xlnt files missing <cstdint> ───────────────────────
# These files use std::uint64_t / std::int32_t but don't include <cstdint>
set(XLNT_FILES_TO_PATCH
  "${xlnt_SOURCE_DIR}/source/utils/time.cpp"
  "${xlnt_SOURCE_DIR}/source/utils/timedelta.cpp"
  "${xlnt_SOURCE_DIR}/source/utils/variant.cpp"
  "${xlnt_SOURCE_DIR}/include/xlnt/cell/phonetic_run.hpp"
  "${xlnt_SOURCE_DIR}/include/xlnt/utils/variant.hpp"
)

foreach(PATCH_FILE ${XLNT_FILES_TO_PATCH})
  if(EXISTS "${PATCH_FILE}")
    file(READ "${PATCH_FILE}" CONTENTS)
    if(NOT CONTENTS MATCHES "#include <cstdint>")
      file(STRINGS "${PATCH_FILE}" FIRST_LINE LIMIT_COUNT 1)
      string(REPLACE "${FIRST_LINE}" "#include <cstdint>\n${FIRST_LINE}"
             CONTENTS "${CONTENTS}")
      file(WRITE "${PATCH_FILE}" "${CONTENTS}")
      message(STATUS "Patched: ${PATCH_FILE}")
    endif()
  endif()
endforeach()

# Fetch tabulate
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
    src/StudentSort.cpp
)

target_link_libraries(StudentManagementSystem PRIVATE xlnt tabulate)