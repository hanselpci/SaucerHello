mkdir build
REM cmake -B build -S . -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release
cmake -B build -S .  -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release %1 %2 %3 %4 %5
