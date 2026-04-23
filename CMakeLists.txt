cmake_minimum_required(VERSION 3.10)
project(BasicInterpreter)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加调试标志
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

# 包含目录
include_directories(include)

# 源文件
set(LIB_SOURCES
    src/Expression.cpp
    src/Lexer.cpp
    src/Parser.cpp
    src/Program.cpp
    src/Recorder.cpp
    src/Statement.cpp
    src/Token.cpp
    src/VarState.cpp
    src/utils/Error.cpp
)

set(SOURCES
    src/Basic.cpp
    ${LIB_SOURCES}
)

# 创建可执行文件
add_executable(code ${SOURCES})

# 创建附着式测试程序
add_executable(attached_test AttachedTest.cpp ${LIB_SOURCES})

# 创建Scope测试程序
add_executable(scope_test ScopeTest.cpp ${LIB_SOURCES})