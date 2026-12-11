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