@echo off
REM Change to the current script directory
cd /d %~dp0

REM Compile with MSVC
cl.exe ^
    /Zi ^
    /EHsc ^
    /nologo ^
    /Fe:main.exe ^
    main.cpp ^
    Tokenizer.cpp ^
    ASTNode.cpp ^
    Parser.cpp ^
    ExpressionNode.cpp ^
    StatementNode.cpp ^
    /std:c++17

REM Pause so you can see errors before window closes
pause
