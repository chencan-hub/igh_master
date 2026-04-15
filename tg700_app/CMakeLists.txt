# CMake 最低版本号要求
cmake_minimum_required(VERSION 3.16)

# ====================== 交叉编译核心配置 ======================
# 指定 ARM64 交叉编译器
set(CMAKE_C_COMPILER "aarch64-linux-gnu-gcc")
# 设置编译目标系统
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

# 项目名称
project(tg700_app C)

# ====================== 编译选项配置 ======================
# 编译选项：拆分编译和链接选项
# 编译警告、C11 标准、调试模式
#set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -std=c11 -g")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -lpthread -lm")

# 显式指定 C 标准
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
# 调试模式
set(CMAKE_BUILD_TYPE Debug)

# ====================== 路径配置 ======================
link_directories(
    ${CMAKE_SYSROOT}/lib
    ${CMAKE_SYSROOT}/usr/lib
    ${PROJECT_SOURCE_DIR}/lib
)

# 头文件目录
include_directories(
	${PROJECT_SOURCE_DIR}/Modbus
	${PROJECT_SOURCE_DIR}/EtherCAT/inc
	${PROJECT_SOURCE_DIR}/include
	${PROJECT_SOURCE_DIR}/lib/include
	${PROJECT_SOURCE_DIR}/lib/include/libxml
	${PROJECT_SOURCE_DIR}/lib/include/igh
	${PROJECT_SOURCE_DIR}/InitPara
	${PROJECT_SOURCE_DIR}/CpuInfo
	${PROJECT_SOURCE_DIR}/StatusCode
	${PROJECT_SOURCE_DIR}/Buffer
	${PROJECT_SOURCE_DIR}/canopen/app
	${PROJECT_SOURCE_DIR}/canopen/include
	${PROJECT_SOURCE_DIR}/canopen/include/unix
)

# ====================== 源文件收集 ======================
aux_source_directory(${PROJECT_SOURCE_DIR}/Modbus MODBUS_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/main MAIN_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/EtherCAT/sc ETHERCAT_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/InitPara INITPARA_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/CpuInfo CPUINFO_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/StatusCode STATUSCODE_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/Buffer BUFFER_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/canopen/app CANOPEN_APP_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/canopen/drivers CANOPEN_DRIVERS_SRCS)
aux_source_directory(${PROJECT_SOURCE_DIR}/canopen/src CANOPEN_SRCS)

set(ALL_SRCS
	${MAIN_SRCS}
	${MODBUS_SRCS}
	${ETHERCAT_SRCS}
	${INITPARA_SRCS}
	${CPUINFO_SRCS}
	${STATUSCODE_SRCS}
	${BUFFER_SRCS}
	${CANOPEN_SRCS}
	${CANOPEN_DRIVERS_SRCS}
	${CANOPEN_APP_SRCS}
)

# ====================== 生成可执行文件 ======================
add_executable(tg700_app ${ALL_SRCS})

# ====================== 宏定义 ======================
target_compile_definitions(
	tg700_app
	PUBLIC
	NOT_USE_DYNAMIC_LOADING
	CO_ENABLE_LSS
	CO_ENABLE_LSS_FS
	DEBUG_ERR_CONSOLE_ON
)

# ====================== 链接库配置 ======================
find_library(FUNC_LIB_ECAT NAMES ethercat PATHS ${PROJECT_SOURCE_DIR}/lib NO_DEFAULT_PATH)
find_library(FUNC_LIB_MISC NAMES miscinfo PATHS ${PROJECT_SOURCE_DIR}/lib NO_DEFAULT_PATH)
find_library(FUNC_LIB_STAT NAMES statuslist PATHS ${PROJECT_SOURCE_DIR}/lib NO_DEFAULT_PATH)
find_library(FUNC_LIB_REC NAMES recordwave PATHS ${PROJECT_SOURCE_DIR}/lib NO_DEFAULT_PATH)
find_library(FUNC_LIB_LOG NAMES zlog PATHS ${PROJECT_SOURCE_DIR}/lib NO_DEFAULT_PATH)
find_library(FUNC_LIB_XML NAMES xml2 PATHS ${PROJECT_SOURCE_DIR}/lib NO_DEFAULT_PATH)
find_library(FUNC_LIB_CSV NAMES csv PATHS ${PROJECT_SOURCE_DIR}/lib NO_DEFAULT_PATH)
find_library(FUNC_LIB_NTP NAMES ntpclient PATHS ${PROJECT_SOURCE_DIR}/lib NO_DEFAULT_PATH)


# 链接库
target_link_libraries(tg700_app
	pthread
    m
    ${FUNC_LIB_ECAT}
    ${FUNC_LIB_MISC}
    ${FUNC_LIB_STAT}
    ${FUNC_LIB_REC}
    ${FUNC_LIB_LOG}
    ${FUNC_LIB_XML}
    ${FUNC_LIB_CSV}
    ${FUNC_LIB_NTP}
)
