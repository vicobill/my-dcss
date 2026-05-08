cmake_minimum_required(VERSION 3.22)
project(crawl-ref)

file(GLOB CRAWL_SOURCES *.cc)
file(GLOB CRAWL_HEADERS *.h)

add_executable(crawl-ref ${CRAWL_SOURCES} ${CRAWL_HEADERS})
target_include_directories(crawl-ref PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
