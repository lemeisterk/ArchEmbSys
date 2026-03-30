@echo off

rmdir /S /Q Prj\Bin          2>>nul
rmdir /S /Q Prj\DebugConfig  2>>nul
rmdir /S /Q .settings    2>>nul
rmdir /S /Q Debug        2>>nul

del Prj\*.depend        2>>nul
del Prj\*.elay          2>>nul
del Prj\*.eds           2>>nul


del Prj\*.uvguix.*    2>>nul
del Prj\*.bak    2>>nul
del Prj\*.dep    2>>nul
del Prj\*.scvd   2>>nul



