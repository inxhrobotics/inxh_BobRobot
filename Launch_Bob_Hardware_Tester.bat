@echo off
cd /d "%~dp0"
python bob_hardware_tester.py
if errorlevel 1 (
    "C:\Program Files (x86)\Thonny\python.exe" bob_hardware_tester.py
)
pause
