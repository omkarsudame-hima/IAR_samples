;; Minimal Cortex-M3 startup for IAR EWARM (iasmarm)
;; Provides: vector table, stack pointer setup, weak default handlers.
;; Reset_Handler jumps to __iar_program_start, which runs the IAR C runtime
;; init (zero-init/copy-init of data, static constructors) and then calls main().

        MODULE  ?cstartup

        ;; The CSTACK block must be placed by the linker config (.icf)
        SECTION CSTACK:DATA:NOROOT(3)

        SECTION .intvec:CODE:NOROOT(2)

        EXTERN  __iar_program_start
        PUBLIC  __vector_table

        DATA
__vector_table:
        DCD     sfe(CSTACK)             ; 0  Initial main stack pointer
        DCD     Reset_Handler           ; 1  Reset
        DCD     NMI_Handler             ; 2  NMI
        DCD     HardFault_Handler       ; 3  Hard fault
        DCD     MemManage_Handler       ; 4  MPU fault
        DCD     BusFault_Handler        ; 5  Bus fault
        DCD     UsageFault_Handler      ; 6  Usage fault
        DCD     0                       ; 7  Reserved
        DCD     0                       ; 8  Reserved
        DCD     0                       ; 9  Reserved
        DCD     0                       ; 10 Reserved
        DCD     SVC_Handler             ; 11 SVCall
        DCD     DebugMon_Handler        ; 12 Debug monitor
        DCD     0                       ; 13 Reserved
        DCD     PendSV_Handler          ; 14 PendSV
        DCD     SysTick_Handler         ; 15 SysTick
        ;; Device-specific IRQ vectors (16+) go here

        THUMB

        SECTION .text:CODE:REORDER:NOROOT(1)
        PUBWEAK Reset_Handler
Reset_Handler:
        LDR     R0, =sfe(CSTACK)        ; make sure MSP is set explicitly
        MOV     SP, R0
        LDR     R0, =__iar_program_start
        BX      R0

        ;; Weak default handlers: spin so a debugger can catch the fault.
        ;; Override any of them by defining a function with the same name in C/C++
        ;; (use extern "C" in C++).
        PUBWEAK NMI_Handler
        PUBWEAK HardFault_Handler
        PUBWEAK MemManage_Handler
        PUBWEAK BusFault_Handler
        PUBWEAK UsageFault_Handler
        PUBWEAK SVC_Handler
        PUBWEAK DebugMon_Handler
        PUBWEAK PendSV_Handler
        PUBWEAK SysTick_Handler
NMI_Handler:
HardFault_Handler:
MemManage_Handler:
BusFault_Handler:
UsageFault_Handler:
SVC_Handler:
DebugMon_Handler:
PendSV_Handler:
SysTick_Handler:
Default_Handler:
        B       Default_Handler

        END
