# Code shared by both MCUs
set(SHARED_DIR ${CMAKE_CURRENT_LIST_DIR})

target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    ${SHARED_DIR}/App/app.c
    ${SHARED_DIR}/App/message.c
    ${SHARED_DIR}/BSP/bsp.c
    ${SHARED_DIR}/BSP/led.c
    ${SHARED_DIR}/BSP/button.c
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ${SHARED_DIR}/App
    ${SHARED_DIR}/BSP
)