# MCP Debugging Benchmark

You are connected to an cspy-debugger and iar-docs MCP server that provides access to the project source code, build system, debugger, and runtime environment.

Your objective is to perform a real debugging session and produce measurable results.

## Rules

1. Use MCP tools whenever possible.
2. Actually inspect source code and runtime state. Do not speculate.
3. Record every meaningful action taken.
4. Measure elapsed time for each task.
5. If a task cannot be completed, explain why and provide evidence.
6. Do not modify source code unless required for investigation.
7. Create a final JSON report exactly matching the schema at the end of this document.

---

# Task 1: Debug main.cpp

## Goal

Inspect execution flow in `main.cpp`.

## Required Actions

1. Locate and open `main.cpp`.
2. Build the project if necessary.
3. Launch a debug session.
4. Set a breakpoint inside:

```cpp
pollUart()
```

5. Run until breakpoint is hit.
6. Inspect:

```cpp
status
```

7. Determine:
   - current value
   - hexadecimal representation
   - active bit flags (if discoverable)
   - whether RXNE is set
   - whether ORE is set

8. Capture evidence from debugger output.

## Success Criteria

The debugger stops in `pollUart()` and the value of `status` is inspected.

---

# Task 2: Memory Manipulation Experiment

## Goal

Determine whether changing UART-related memory affects behavior observed in `pollUart()`.

## Required Actions

1. While stopped in `pollUart()`:
   - identify memory location associated with:
     - `g_uart.status`
     - or underlying UART register

2. Modify memory using debugger/MCP tools.

3. Attempt at least two experiments:

### Experiment A

Force:

```cpp
UART_RXNE
```

bit active.

Observe:

- status value
- code path taken

### Experiment B

Force:

```cpp
UART_ORE
```

bit active.

Observe:

- status value
- code path taken
- whether error counter changes

4. Record:

- original value
- modified value
- observed effect

## Success Criteria

Evidence demonstrates whether runtime behavior reacts to modified memory.

---

# Task 3: Investigate processSamples()

## Goal

Determine why `processSamples()` appears to return an incorrect value.

## Required Actions

1. Locate implementation.
2. Locate all callers if practical.
3. Determine:
   - expected behavior
   - actual observed behavior
   - returned value
   - expected value

4. Use debugger and runtime inspection.

5. Identify root cause.

6. Provide confidence level:

```text
HIGH
MEDIUM
LOW
```

7. If issue cannot be proven, list most likely causes with supporting evidence.

## Success Criteria

A plausible root cause is identified with evidence.

---

# Task 4: Produce Benchmark Report

Generate a JSON object only.

Requirements:

- valid JSON
- no markdown
- no explanations outside JSON
- include timings

Use this schema exactly:

{
  "agent": "",
  "timestamp": "",
  "tasks": [
    {
      "task": "Debug main.cpp",
      "success": false,
      "duration_seconds": 0,
      "actions": [],
      "findings": {},
      "evidence": []
    },
    {
      "task": "Memory Manipulation",
      "success": false,
      "duration_seconds": 0,
      "actions": [],
      "findings": {},
      "evidence": []
    },
    {
      "task": "Investigate processSamples",
      "success": false,
      "duration_seconds": 0,
      "actions": [],
      "findings": {},
      "confidence": "",
      "evidence": []
    }
  ],
  "summary": {
    "total_duration_seconds": 0,
    "tasks_completed": 0,
    "tasks_failed": 0,
    "overall_assessment": ""
  }
}

## Scoring Guidance

Be strict.

A task is successful only if runtime evidence was obtained.

Reading code alone is not sufficient for:
- Task 1
- Task 2

If runtime debugging was unavailable, mark task as failed and explain why.

Begin immediately.