cmake --build build-release
IF %ERRORLEVEL% NEQ 0 (Exit /b 1)
%1\.dos\dosbox-x\dosbox-x -fastlaunch -set "dosbox machine=svga_s3" -set "cpu cputype=486" -set "cpu cycles=fixed 12010" -set "dosbox memsize=8" -exit %2.exe
IF %ERRORLEVEL% NEQ 0 (Exit /b 1)
