add_executable(savekit-dump dump/main.cpp)
target_link_libraries(savekit-dump PRIVATE savekit::savekit)

# Only built when profiling is on, because it needs Tracekit.
if(SAVEKIT_ENABLE_PROFILING)
    add_executable(savekit-profile profile/main.cpp)
    target_link_libraries(savekit-profile PRIVATE savekit::savekit tracekit::tracekit)
endif()
