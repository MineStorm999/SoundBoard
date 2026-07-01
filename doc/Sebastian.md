# Sebastians Notizen

`.vscode/settings.json`:

```json
{
    "files.trimFinalNewlines": true,
    "files.trimTrailingWhitespace": true,
    "cmake.configureSettings": {
        "CMAKE_PREFIX_PATH": "C:\\apps\\Qt\\6.11.1\\msvc2022_64\\lib\\cmake",
        "CMAKE_INSTALL_PREFIX": "${env:USERPROFILE}\\source\repos\\install"
    },
     "cmake.environment": {
        "PATH": "${env:PATH};C:\\apps\\Qt\\6.11.1\\msvc2022_64\\bin"
    }
}
```

`.vscode/launch.json` - nicht nötig, wenn das mit cmake path oben geht

```json
    // ....
        {
            "name": "appPnPCompanion",
            "type": "cppvsdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/Debug/appPnPCompanion.exe",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${fileDirname}",
            "environment": [
                {
                    "name": "PATH",
                    "value": "%PATH%;C:\\Apps\\qt\\6.11.1\\msvc2022_64\\bin"
                }
            ],
            "console": "internalConsole"
        }
```

```cmd
C:\Users\brandt2\source\repos\SoundBoard\build\Debug>
PATH=%PATH%;C:\Apps\qt\6.8.3\msvc2022_64\bin
SoundBoard.exe
```
