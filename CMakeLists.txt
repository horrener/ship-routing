cmake_minimum_required(VERSION 3.21)

project(ship-routing CXX)
set(CMAKE_CXX_STANDARD 17)
set(SHORT_PROJECT_NAME "sr")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DELPP_NO_DEFAULT_LOG_FILE")

find_package(Osmium 2.15.0 REQUIRED pbf)

include_directories(${OSMIUM_INCLUDE_DIRS})

include_directories(3rd-party)
include_directories(src)

add_library(logging STATIC
        3rd-party/easyloggingpp/easylogging++.cc
        src/tools/log.h
)
add_library(loggingParallel STATIC
        3rd-party/easyloggingpp/easylogging++.cc
        src/tools/log.h
)
target_compile_options(loggingParallel PUBLIC "-DELPP_THREAD_SAFE")

add_library(input-parser STATIC src/tools/input_parser.cpp)

set(CORE_SRC_FILES src/orig/graph.cpp
        src/preprocessing/node_connector.cpp
        src/preprocessing/node_generator.cpp
        src/preprocessing/data_processing.cpp
        src/aliases.h
)
add_library(core STATIC ${CORE_SRC_FILES})
target_link_libraries(core ${OSMIUM_PBF_LIBRARIES})

add_executable(${SHORT_PROJECT_NAME}-server
        src/server/sr_server.cpp
        src/server/socket_server.cpp
        src/orig/dijkstra.cpp
        src/query_result.h
        src/ch/ch_graph.cpp
        src/ch/bi_dijkstra.cpp
)
target_link_libraries(${SHORT_PROJECT_NAME}-server logging input-parser core)

add_executable(${SHORT_PROJECT_NAME}-bench
        src/orig/sr_bench.cpp
        src/orig/graph.cpp
        src/orig/dijkstra.cpp
        src/query_result.h
)
target_link_libraries(${SHORT_PROJECT_NAME}-bench logging input-parser)

add_executable(${SHORT_PROJECT_NAME}-graph
        src/orig/sr_graph.cpp
)
target_link_libraries(${SHORT_PROJECT_NAME}-graph logging input-parser core)

add_executable(${SHORT_PROJECT_NAME}-merger
        src/preprocessing/sr_merger.cpp
        src/preprocessing/data_processing.cpp
)
target_link_libraries(${SHORT_PROJECT_NAME}-merger ${OSMIUM_PBF_LIBRARIES} logging input-parser)



add_executable(${SHORT_PROJECT_NAME}-contraction
        src/ch/sr_contraction.cpp
        src/ch/dijkstra.cpp
        src/ch/intermediate_graph.cpp
        src/ch/contractor.cpp
        src/ch/independent_set_contractor.cpp
        src/ch/single_contractor.cpp
        src/tools/valid_list.cpp
        src/ch/ch_graph.cpp
        src/orig/dijkstra.cpp
        src/orig/graph.cpp
        src/aliases.h
)
target_link_libraries(${SHORT_PROJECT_NAME}-contraction logging input-parser)

add_executable(${SHORT_PROJECT_NAME}-ch-bench
        src/ch/sr_ch_bench.cpp
        src/ch/bi_dijkstra.cpp
        src/ch/ch_graph.cpp
        src/aliases.h
        src/query_result.h
)
target_link_libraries(${SHORT_PROJECT_NAME}-ch-bench logging input-parser)

add_executable(${SHORT_PROJECT_NAME}-validate
        src/ch/sr_validate.cpp
        src/ch/bi_dijkstra.cpp
        src/ch/ch_graph.cpp
        src/orig/graph.cpp
        src/orig/dijkstra.cpp
        src/aliases.h
        src/query_result.h
)
target_link_libraries(${SHORT_PROJECT_NAME}-validate loggingParallel input-parser)
