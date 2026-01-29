#***************CMakeLists.txt*********************
#set (CMAKE_C_COMPILER "/opt/qt/qt/gnu-gcc/gcc-linaro-7.5.0-2019.12-x86_64_aarch64-linux-gnu/bin/aarch64-linux-gnu-gcc")
#set(CMAKE_C_COMPILER "/home/chencan/RK3568/rk356x_linux_release_v1.3.1_20221120/prebuilts/gcc/linux-x86/aarch64/gcc-linaro-6.3.1-2017.05-x86_64_aarch64-linux-gnu/bin/aarch64-linux-gnu-gcc")
#set (CMAKE_CXX_COMPILER "arm-linux-gnueabihf-g++") #c++编译使用这个
# CMake 最低版本号要求
set(CMAKE_C_COMPILER "aarch64-linux-gnu-gcc")
cmake_minimum_required(VERSION 3.16)

# 设置工程名
project (EtherCAT_Demo)

set(CMAKE_C_FLAGS -lpthread) #编译命令后缀 因为使用了线程，需要添加-lpthread
#set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -O2")
# 链接pthread用target_link_libraries或find_package(Threads)
#set(CMAKE_CXX_FLAGS -lpthread)#c++使用这个
set(CMAKE_C_STANDARD 11)
set(CMAKE_BUILD_TYPE Debug)

#set(CMAKE_SYSROOT "/usr/local/arm64/gcc-linaro-6.3.1-2017.05-x86_64_aarch64-linux-gnu/aarch64-linux-gnu/libc")
#set(CMAKE_SYSROOT "/home/chencan/RK3568/rk356x_linux_release_v1.3.1_20221120/prebuilts/gcc/linux-x86/aarch64/gcc-linaro-6.3.1-2017.05-x86_64_aarch64-linux-gnu/aarch64-linux-gnu/libc")
link_directories(
    ${CMAKE_SYSROOT}/lib
    ${CMAKE_SYSROOT}/usr/lib
)

find_package(Threads REQUIRED)

include_directories (Modbus )#包含头文件目录e

include_directories (EtherCAT/inc )#包含头文件目录
include_directories(include)
include_directories(lib/include)
include_directories(lib/include/libxml)
include_directories(lib/include/igh)

include_directories (InitPara)#包含头文件目录
include_directories (CpuInfo)#包含头文件目录
include_directories (StatusCode)#包含头文件目录
include_directories (Buffer)#包含头文件目录



aux_source_directory(${PROJECT_SOURCE_DIR}/Modbus MODBUS_SRCS)#添加Modbus

aux_source_directory(${PROJECT_SOURCE_DIR}/main MAIN_SRCS)#添加main
aux_source_directory(${PROJECT_SOURCE_DIR}/EtherCAT/sc ETHERCAT_SRCS)#添加EtherCAT
aux_source_directory(${PROJECT_SOURCE_DIR}/InitPara INITPARA_SRCS)#添加TCP
aux_source_directory(${PROJECT_SOURCE_DIR}/CpuInfo CPUINFO_SRCS)#添加TCP
aux_source_directory(${PROJECT_SOURCE_DIR}/StatusCode STATUSCODE_SRCS)#添加TCP
aux_source_directory(${PROJECT_SOURCE_DIR}/Buffer BUFFER_SRCS)#添加TCP

# 指定生成目标canopen_exe
add_executable(EtherCAT_app ${MAIN_SRCS}  ${MODBUS_SRCS}  ${ETHERCAT_SRCS} ${INITPARA_SRCS} ${CPUINFO_SRCS} ${STATUSCODE_SRCS} ${BUFFER_SRCS})

find_library(FUNC_LIB_ECAT ethercat ${PROJECT_BINARY_DIR}/../lib)
find_library(FUNC_LIB_MISC miscinfo ${PROJECT_BINARY_DIR}/../lib)
find_library(FUNC_LIB_STAT statuslist ${PROJECT_BINARY_DIR}/../lib)
find_library(FUNC_LIB_REC recordwave ${PROJECT_BINARY_DIR}/../lib)
find_library(FUNC_LIB_LOG zlog ${PROJECT_BINARY_DIR}/../lib)
find_library(FUNC_LIB_XML xml2 ${PROJECT_BINARY_DIR}/../lib)
find_library(FUNC_LIB_CSV csv ${PROJECT_BINARY_DIR}/../lib)
find_library(FUNC_LIB_NTP ntpclient ${PROJECT_BINARY_DIR}/../lib)

target_link_libraries(EtherCAT_app ${FUNC_LIB_ECAT} ${FUNC_LIB_MISC} ${FUNC_LIB_STAT} ${FUNC_LIB_REC} ${FUNC_LIB_LOG} ${FUNC_LIB_XML} ${FUNC_LIB_CSV} ${FUNC_LIB_NTP} pthread m)

 