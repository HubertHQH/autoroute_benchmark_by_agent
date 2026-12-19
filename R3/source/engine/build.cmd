@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
for %%f in (fast negotiate deep extended) do (
cl /nologo /O2 /EHsc /std:c++17 /utf-8 %%f.cpp /Fe:%%f.exe
if errorlevel 1 exit /b 1
)
