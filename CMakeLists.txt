cmake_minimum_required(VERSION 3.28)
project(ufficio_delle_poste C)

file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")

# Forza CMake a mettere gli eseguibili lì dentro
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wvla -Wextra -Werror")

include_directories(director)
include_directories(supplier)
include_directories(user)
include_directories(worker)
include_directories(add_users)

add_executable(main main.c)
add_executable(director
    director/director.c
    director/orchestrator.c
    director/simulation.c
    director/simulation_ipc.c
    config/config.c
    lib/ipc.c
    lib/services.c
)

add_executable(supplier 
    supplier/supplier.c
    supplier/supplier_ipc.c
    supplier/supplier_simulation.c
    supplier/supplier_conditions.c
    lib/utils/path_utils.c
    lib/common/common_ipc.c
    lib/ipc.c
    lib/services.c
)
add_executable(user 
    user/user.c
    user/user_ipc.c
    user/user_decision.c
    user/user_simulation.c
    lib/common/common_ipc.c
    lib/utils/path_utils.c
    lib/ipc.c
    lib/services.c
)
add_executable(worker 
    worker/worker.c
    worker/worker_ipc.c
    worker/worker_simulation.c
    worker/worker_conditions.c
    lib/utils/path_utils.c
    lib/common/common_ipc.c
    lib/ipc.c
    lib/services.c
)
add_executable(add_users 
    add_users.c
    lib/utils/path_utils.c
    lib/ipc.c
    lib/services.c
)