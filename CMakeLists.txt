cmake_minimum_required(VERSION 3.2)
project(CIRCULAR_BUFFER CXX)

set(header_files
	${PROJECT_SOURCE_DIR}/include/circular_buffer.hpp)

add_library(circular_buffer INTERFACE)

target_sources(circular_buffer INTERFACE $<BUILD_INTERFACE:${detail_header_files} ${header_files}>)
target_include_directories(circular_buffer INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/>)
target_include_directories(circular_buffer SYSTEM INTERFACE $<INSTALL_INTERFACE:$<INSTALL_PREFIX>/include>)

option(JM_CIRCULAR_BUFFER_BUILD_TESTS "Build tests for circular buffer" ON)

if (JM_CIRCULAR_BUFFER_BUILD_TESTS)
	add_executable(tests_main ${CMAKE_CURRENT_SOURCE_DIR}/test/main.cpp)
	target_link_libraries(tests_main circular_buffer)

	# catch integration for tests

	set (CATCH_INCLUDE_PATH "${PROJECT_SOURCE_DIR}/Catch/include")

	include ("${PROJECT_SOURCE_DIR}/Catch/contrib/ParseAndAddCatchTests.cmake")

	set (TEST_APP_NAME "circular_buffer_test")

	include_directories (${PROJECT_SOURCE_DIR}/include ${CATCH_INCLUDE_PATH})

	set (TEST_SOURCE_FILES
			${PROJECT_SOURCE_DIR}/test/main.cpp)

	#set target executable
	add_executable (${TEST_APP_NAME} ${TEST_SOURCE_FILES})

	#add the library
	target_link_libraries (${TEST_APP_NAME} circular_buffer)

	enable_testing()

	ParseAndAddCatchTests (${TEST_APP_NAME})

	if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT MSVC)
		add_executable(no_exceptions test/no_exceptions.cpp)
		target_link_libraries(no_exceptions circular_buffer)
		target_compile_options(no_exceptions PRIVATE -fno-exceptions)
		add_test(NAME no_exceptions COMMAND no_exceptions)
	endif()

	# Each target must fail to compile because the element constructor is deleted.
	foreach(case COPY_ATOMIC MOVE_ATOMIC COPY_MOVE_ONLY MOVE_COPY_ONLY)
		set(target reject_${case})
		add_executable(${target} EXCLUDE_FROM_ALL test/deleted_constructor.cpp)
		target_link_libraries(${target} circular_buffer)
		target_compile_definitions(${target} PRIVATE ${case})
		add_test(NAME ${target} COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
			--config $<CONFIG> --target ${target})
		set_tests_properties(${target} PROPERTIES WILL_FAIL TRUE RUN_SERIAL TRUE)
	endforeach()
endif()
