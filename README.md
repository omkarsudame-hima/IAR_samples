# IAR_samples
Playground for IAR projects

## MCP for IAR CSPY
This should be saved as .vscode/mcp.json
```json
{
  "servers": {
     "cspy-debugger": {
      "type": "stdio",
      "command": "iar-cspy-mcp",
      "args": ["--iar-path", "C:\\Program Files\\IAR Systems\\Embedded Workbench 9.2"]
    },
    "iar-docs": {
      "type": "http",
      "url": "https://docs-mcp.iar.com/mcp"
    }
  }
}
```

## Debugging without AI
add this to .vscode/tasks.json
```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "build",
      "type": "shell",
      "command": "${workspaceFolder}\\build.bat",
      "group": { "kind": "build", "isDefault": true },
      "problemMatcher": []
    }
  ]
}
```
add this to .vscode/launch.json
```
{
    "version": "0.2.0",
    "configurations": [
        {
            "type": "cspy",
            "request": "launch",
            "name": "Hello World Debug (CMake)",
            "target": "arm",
            "program": "${workspaceFolder}/build/hello_world.elf",
            "stopOnEntry": true,
            "workbenchPath": "C:/Program Files/IAR Systems/Embedded Workbench 9.2",
            "driver": "Simulator",
            "driverOptions": [
                "--endian=little",
                "--cpu=Cortex-M3"
            ],
            "preLaunchTask": "build"
        }
    ]
}
```