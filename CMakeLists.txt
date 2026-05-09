cmake_minimum_required(VERSION 3.27) # CLion'un otomatik verdiği sürüm kalabilir
project(LojiGraf C)

set(CMAKE_C_STANDARD 11)

# Başlık (header) dosyalarının bulunduğu klasörü CMake'e tanıtıyoruz
include_directories(include)

# Projedeki tüm kaynak dosyalarını derlemek üzere ekliyoruz
add_executable(LojiGraf
        src/main.c
        src/graph.c
        src/hash.c
        src/system.c
)