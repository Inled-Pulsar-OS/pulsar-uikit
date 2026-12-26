#es: Versión mínima de CMake que entiende este archivo.
#en: Minimum CMake version that understands this file.
cmake_minimum_required(VERSION 3.21)

#es: El nombre del proyecto y el lenguaje (CXX = C++).
#en: The project name and its language (CXX = C++).
project(hello CXX)

#es: Busca uikit en el sistema. REQUIRED: si no está, para con un error claro.
#en: Look for uikit on the system. REQUIRED: if it is missing, stop with a clear error.
find_package(uikit REQUIRED)

#es: Crea el programa "hello" a partir de main.cpp.
#en: Create the program "hello" from main.cpp.
add_executable(hello main.cpp)

#es: Enlaza (une) el programa con la librería uikit.
#en: Link (join) the program with the uikit library.
target_link_libraries(hello PRIVATE uikit::uikit)
