@echo off
rc /nologo assets\app.rc
if %errorlevel% neq 0 exit /b %errorlevel%
cl /EHsc /MD /std:c++17 src\*.cpp assets\app.res /I"C:\raylib\include" /link /LIBPATH:"C:\raylib\lib" raylib.lib opengl32.lib gdi32.lib winmm.lib user32.lib shell32.lib /OUT:SLIMEBOUND.exe
if %errorlevel% neq 0 (
    echo [ERROR] Kompilasi gagal!
    pause
    exit /b %errorlevel%
)
SLIMEBOUND.exe