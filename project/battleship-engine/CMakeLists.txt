cmake_minimum_required(VERSION 3.16)
project(BattleshipEngine C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)   # raylib/glfw are C, newer gcc defaults to C23 which can break stuff

# default to Release, the benchmark is like 10x slower in Debug
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# ---------------- engine (all the solver code) ----------------
add_library(engine STATIC
  src/Board.cpp
  src/BoardGenerator.cpp
  src/Solver.cpp
  src/RandomSolver.cpp
  src/HuntTargetSolver.cpp
  src/IndexedMaxHeap.cpp
  src/PlacementTable.cpp
  src/ProbabilitySolver.cpp
  src/BitboardSolver.cpp
  src/EntropySolver.cpp
  src/Benchmark.cpp
)
target_include_directories(engine PUBLIC include)

# on windows + mingw link everything statically, otherwise the exe sometimes
# grabs the wrong libstdc++ dll from PATH and just silently exits (happened to us)
if(MINGW)
  set(STATIC_FLAGS -static)
endif()

# ---------------- command line benchmark ----------------
add_executable(battleship_bench app/main.cpp)
target_link_libraries(battleship_bench engine)
target_link_options(battleship_bench PRIVATE ${STATIC_FLAGS})

# ---------------- tests ----------------
add_executable(battleship_tests tests/test_basic.cpp)
target_link_libraries(battleship_tests engine)
target_link_options(battleship_tests PRIVATE ${STATIC_FLAGS})

# ---------------- gui (needs raylib, downloaded automatically) ----------------
option(BUILD_GUI "Build the raylib GUI (downloads raylib on first configure)" ON)

if(BUILD_GUI)
  include(FetchContent)
  # raylib's own cmake files are old, cmake 4 complains without this
  set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  FetchContent_MakeAvailable(raylib)

  add_executable(battleship_gui gui/gui_main.cpp)
  target_link_libraries(battleship_gui engine raylib)
  target_link_options(battleship_gui PRIVATE ${STATIC_FLAGS})
  if(WIN32)
    target_link_libraries(battleship_gui winmm)
  endif()
endif()
