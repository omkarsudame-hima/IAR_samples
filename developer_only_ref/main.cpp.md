# Content
// Cortex-M3 debugging demo - scenarios:  
//   1. uint8 overflow   : main -> processSamples -> accumulate -> addSample  
//                         break in addSample when it wraps; check Call Stack + Locals  
//   2. UART status      : pollUart() reads a status register, edit it in the Memory window  
//   3. Registers/memory : g_uart, g_samples  
//
// The UART simulated in RAM so this also runs in the C-SPY simulator.  
// On real hardware, point UART at the device's register addresses instead.  