cmake_minimum_required(VERSION 3.21)

project(ship-routing CXX)
set(CMAKE_CXX_STANDARD 17)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DELPP_NO_DEFAULT_LOG_FILE")

find_package(Osmium 2.15.0 REQUIRED pbf)

include_directories(${OSMIUM_INCLUDE_DIRS})

include_directories(3rd-party)

set(SRC_FILES src/graph.cpp
        src/node_connector.cpp
        src/socket_server.cpp
        src/dijkstra.cpp
        3rd-party/easyloggingpp/easylogging++.cc
        src/log.h
        src/node_generator.cpp
        src/data_processing.cpp
        src/input_parser.cpp
)

add_executable(${PROJECT_NAME}-server src/ship-routing-server.cpp ${SRC_FILES})
target_link_libraries(${PROJECT_NAME}-server ${OSMIUM_PBF_LIBRARIES})

add_executable(${PROJECT_NAME}-bench src/ship-routing-bench.cpp ${SRC_FILES})
target_link_libraries(${PROJECT_NAME}-bench ${OSMIUM_PBF_LIBRARIES})
target_compile_options(${PROJECT_NAME}-bench PRIVATE "-DELPP_THREAD_SAFE")

add_executable(${PROJECT_NAME}-graph src/ship-routing-graph.cpp ${SRC_FILES})
target_link_libraries(${PROJECT_NAME}-graph ${OSMIUM_PBF_LIBRARIES})

add_executable(${PROJECT_NAME}-merger src/ship-routing-merger.cpp ${SRC_FILES})
target_link_libraries(${PROJECT_NAME}-merger ${OSMIUM_PBF_LIBRARIES})

add_executable(ch src/ch/dijkstra.cpp
                src/ch/intermediate_graph.cpp
                src/ch/node_contractor.cpp
                src/ch/main.cpp
                src/ch/graph_preprocessing.cpp
                3rd-party/easyloggingpp/easylogging++.cc
                src/graph.cpp
                src/log.h
        src/ch/valid_list.cpp
        src/ch/graph.cpp)
