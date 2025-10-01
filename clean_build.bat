cd build
msbuild /t:Clean /p:Configuration=Release SaucerDemo.sln
msbuild /t:Clean /p:Configuration=Debug SaucerDemo.sln
cd ..