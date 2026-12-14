
# Load from a freshly prepared, pinned OpenGOAL project using
# -DCMAKE_PROJECT_jak_INCLUDE=<this absolute file>.  Compile tools only:
# cmake --build <build> --target jak_owner_extract jak_owner_merc jak_owner_face jak_owner_lake
cmake_minimum_required(VERSION 3.20)
set_property(GLOBAL PROPERTY JAK_OWNER_HELPER_DIR "${CMAKE_CURRENT_LIST_DIR}")

function(add_jak_owner_preview_tools)
  get_property(owner_dir GLOBAL PROPERTY JAK_OWNER_HELPER_DIR)
  if(NOT TARGET decomp OR NOT TARGET common)
    message(FATAL_ERROR "These owner-local tools need the pinned OpenGOAL targets.")
  endif()

  add_executable(jak_owner_extract "${owner_dir}/open-goal-local-misty-driver.cpp")
  target_include_directories(jak_owner_extract PRIVATE "${CMAKE_SOURCE_DIR}")
  target_link_libraries(jak_owner_extract PRIVATE
    decomp common lzokay fmt stb_image tiny_gltf sound)

  add_executable(jak_owner_merc "${owner_dir}/Extract-Original-Merc-Tables.cpp")
  target_include_directories(jak_owner_merc PRIVATE "${CMAKE_SOURCE_DIR}")
  target_link_libraries(jak_owner_merc PRIVATE common fmt)

  add_executable(jak_owner_face "${owner_dir}/Extract-Original-Face-Roster.cpp")
  target_include_directories(jak_owner_face PRIVATE "${CMAKE_SOURCE_DIR}")
  target_link_libraries(jak_owner_face PRIVATE common fmt)

  add_executable(jak_owner_lake "${owner_dir}/read-original-training-lake-strips.cpp")
  target_include_directories(jak_owner_lake PRIVATE "${CMAKE_SOURCE_DIR}")
  target_link_libraries(jak_owner_lake PRIVATE common fmt)
endfunction()

cmake_language(DEFER CALL add_jak_owner_preview_tools)
