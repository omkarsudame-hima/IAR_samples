// Cortex-M3 debugging demo.
//
// Each scenario is meant to be observed in the IAR C-SPY debugger:
//   1. Watch / Live Watch  : g_counter, g_stats, g_state, g_ring, g_matrix
//   2. Registers window    : R0-R3 (args/return), SP, LR, PC, xPSR flags (N,Z,C,V)
//   3. Memory window       : g_buffer, g_ring, g_matrix, .noinit block, stack
//   4. Call stack          : recursion (factorial, fibonacci) and nested calls
//   5. Data breakpoints    : g_watched (write), g_buffer[] (access)
//   6. Peripherals         : SysTick, DWT->CYCCNT (Registers > Core / System)
//   7. Conditional bkpts   : g_counter % 16 == 0, g_state == State::Process

#include <cstdint>
#include <cstddef>

#if defined(__ICCARM__)
#include <intrinsics.h>
#endif

// ---------------------------------------------------------------------------
// Memory-mapped Cortex-M3 core registers (browse them in the Memory window)
// ---------------------------------------------------------------------------
namespace reg
{
constexpr uint32_t SYST_CSR = 0xE000E010u;  // SysTick control/status
constexpr uint32_t SYST_RVR = 0xE000E014u;  // SysTick reload value
constexpr uint32_t SYST_CVR = 0xE000E018u;  // SysTick current value
constexpr uint32_t DEMCR    = 0xE000EDFCu;  // Debug exception & monitor control
constexpr uint32_t DWT_CTRL = 0xE0001000u;
constexpr uint32_t DWT_CYCCNT = 0xE0001004u;

inline volatile uint32_t &at(uint32_t addr)
{
  return *reinterpret_cast<volatile uint32_t *>(addr);
}
}  // namespace reg

// ---------------------------------------------------------------------------
// Globals: placed in different sections so they show up at distinct addresses
// ---------------------------------------------------------------------------
volatile uint32_t g_counter = 0;          // .bss  - incremented every iteration
volatile uint32_t g_watched = 0;          // set a write data breakpoint here
volatile uint32_t g_tick = 0;             // updated from SysTick_Handler
volatile uint32_t g_cycles = 0;           // DWT cycle count of last workload
const uint32_t    g_constTable[8] = {1, 2, 4, 8, 16, 32, 64, 128};  // .rodata (flash)
uint8_t           g_buffer[32];           // fill / checksum / corruption target
int32_t           g_matrix[3][3];         // 2-D array: inspect as rows in Watch

#if defined(__ICCARM__)
__no_init volatile uint32_t g_noinit[4];  // survives reset: check after a reset
#else
volatile uint32_t g_noinit[4];
#endif

struct Point
{
  int x;
  int y;
};

struct Stats
{
  uint32_t min;
  uint32_t max;
  uint32_t sum;
  uint16_t samples;
  uint8_t  flags;   // bit0: overflow, bit1: negative seen, bit2: ring wrapped
  uint8_t  pad;     // padding is visible in the memory window
};

enum class State : uint8_t
{
  Init,
  Fill,
  Process,
  Verify,
  Idle
};

volatile State g_state = State::Init;
Stats          g_stats = {0xFFFFFFFFu, 0, 0, 0, 0, 0};

// Fixed-size ring buffer: watch head/tail/count and the wrap-around
struct Ring
{
  uint32_t data[8];
  uint8_t  head;
  uint8_t  tail;
  uint8_t  count;
};
Ring g_ring = {};

// ---------------------------------------------------------------------------
// Core register helpers (observe R0-R3, SP, LR, xPSR while stepping)
// ---------------------------------------------------------------------------
static uint32_t readSp()
{
#if defined(__ICCARM__)
  return __get_SP();
#else
  return 0;
#endif
}

static void enableCycleCounter()
{
  reg::at(reg::DEMCR) |= (1u << 24);   // TRCENA
  reg::at(reg::DWT_CYCCNT) = 0;
  reg::at(reg::DWT_CTRL) |= 1u;        // CYCCNTENA
}

static void startSysTick(uint32_t reload)
{
  reg::at(reg::SYST_RVR) = reload & 0x00FFFFFFu;
  reg::at(reg::SYST_CVR) = 0;
  reg::at(reg::SYST_CSR) = 0x7u;       // clock = core, TICKINT, ENABLE
}

extern "C" void SysTick_Handler(void)
{
  ++g_tick;                            // breakpoint here to see exception entry (LR=0xFFFFFFF9)
}

// ---------------------------------------------------------------------------
// Scenario 1: arithmetic and flags - step in disassembly, watch xPSR N/Z/C/V
// ---------------------------------------------------------------------------
static int add(int a, int b)
{
  return a + b;
}

static uint32_t saturatingAdd(uint32_t a, uint32_t b, bool &overflow)
{
  uint32_t r = a + b;
  overflow = (r < a);                  // carry out -> C flag
  return overflow ? 0xFFFFFFFFu : r;
}

static void flagDemo()
{
  bool ovf = false;
  volatile int      neg  = add(-5, 5);                      // Z flag set
  volatile int      neg2 = add(3, -10);                     // N flag set
  volatile uint32_t sat  = saturatingAdd(0xFFFFFFF0u, 0x20u, ovf);  // carry
  g_stats.flags = static_cast<uint8_t>((g_stats.flags & ~1u) | (ovf ? 1u : 0u));
  if (neg2 < 0)
  {
    g_stats.flags |= 2u;
  }
  (void)neg;
  (void)sat;
}

// ---------------------------------------------------------------------------
// Scenario 2: recursion - watch the Call Stack window and SP shrink
// ---------------------------------------------------------------------------
static uint32_t factorial(uint32_t n)
{
  return (n <= 1) ? 1 : n * factorial(n - 1);
}

static uint32_t fibonacci(uint32_t n)
{
  if (n < 2)
  {
    return n;
  }
  return fibonacci(n - 1) + fibonacci(n - 2);
}

// ---------------------------------------------------------------------------
// Scenario 3: struct / reference manipulation
// ---------------------------------------------------------------------------
static void movePoint(Point &p, int dx, int dy)
{
  p.x = add(p.x, dx);
  p.y = add(p.y, dy);
}

static void swapPoints(Point *a, Point *b)   // pointers: watch R0/R1 hold addresses
{
  const Point t = *a;
  *a = *b;
  *b = t;
}

// ---------------------------------------------------------------------------
// Scenario 4: buffers, checksum and (optional) deliberate corruption
// ---------------------------------------------------------------------------
static void fillBuffer(uint8_t seed)
{
  for (size_t i = 0; i < sizeof(g_buffer); ++i)
  {
    g_buffer[i] = static_cast<uint8_t>(seed + i * 3u);   // memory window: byte pattern
  }
}

static uint32_t checksum(const uint8_t *data, size_t len)
{
  uint32_t a = 1, b = 0;                                 // Adler-32 style
  for (size_t i = 0; i < len; ++i)
  {
    a = (a + data[i]) % 65521u;
    b = (b + a) % 65521u;
  }
  return (b << 16) | a;
}

static void bubbleSort(uint8_t *data, size_t len)
{
  for (size_t i = 0; i + 1 < len; ++i)
  {
    for (size_t j = 0; j + 1 < len - i; ++j)
    {
      if (data[j] > data[j + 1])
      {
        const uint8_t t = data[j];
        data[j] = data[j + 1];
        data[j + 1] = t;
      }
    }
  }
}

// ---------------------------------------------------------------------------
// Scenario 5: ring buffer wrap-around
// ---------------------------------------------------------------------------
static void ringPush(Ring &r, uint32_t v)
{
  r.data[r.head] = v;
  r.head = static_cast<uint8_t>((r.head + 1u) % 8u);
  if (r.count == 8u)
  {
    r.tail = static_cast<uint8_t>((r.tail + 1u) % 8u);   // overwrite oldest
    g_stats.flags |= 4u;
  }
  else
  {
    ++r.count;
  }
}

static bool ringPop(Ring &r, uint32_t &v)
{
  if (r.count == 0u)
  {
    return false;
  }
  v = r.data[r.tail];
  r.tail = static_cast<uint8_t>((r.tail + 1u) % 8u);
  --r.count;
  return true;
}

// ---------------------------------------------------------------------------
// Scenario 6: 2-D array / matrix multiply
// ---------------------------------------------------------------------------
static void matrixDemo(int32_t seed)
{
  int32_t a[3][3], b[3][3];                 // locals: appear in Locals window / stack
  for (int i = 0; i < 3; ++i)
  {
    for (int j = 0; j < 3; ++j)
    {
      a[i][j] = seed + i * 3 + j;
      b[i][j] = (i == j) ? 2 : 0;           // 2 * identity
    }
  }
  for (int i = 0; i < 3; ++i)
  {
    for (int j = 0; j < 3; ++j)
    {
      int32_t acc = 0;
      for (int k = 0; k < 3; ++k)
      {
        acc += a[i][k] * b[k][j];
      }
      g_matrix[i][j] = acc;                 // expect 2 * a
    }
  }
}

// ---------------------------------------------------------------------------
// Scenario 7: statistics (min / max / sum) with a timed workload
// ---------------------------------------------------------------------------
static void updateStats(uint32_t sample)
{
  if (sample < g_stats.min) { g_stats.min = sample; }
  if (sample > g_stats.max) { g_stats.max = sample; }
  g_stats.sum += sample;
  ++g_stats.samples;
}

static uint32_t timedWorkload()
{
  const uint32_t start = reg::at(reg::DWT_CYCCNT);
  const uint32_t f = factorial(8) + fibonacci(10);
  g_cycles = reg::at(reg::DWT_CYCCNT) - start;   // cycles consumed (simulator/HW)
  return f;
}

// ---------------------------------------------------------------------------
// Entry point
// ---------------------------------------------------------------------------
int main()
{
  int   values[5] = {1, 2, 3, 4, 5};
  int   sum = 0;
  Point p = {0, 0};
  Point q = {100, 200};

  g_noinit[0] = g_noinit[0] + 1u;           // counts resets across restarts
  enableCycleCounter();
  startSysTick(0x00FFFFFFu);

  for (int i = 0; i < 5; ++i)
  {
    sum = add(sum, values[i]);
  }

  const uint32_t fact = factorial(5);
  flagDemo();
  matrixDemo(1);

  uint32_t lastChecksum = 0;
  uint32_t popped = 0;
  volatile uint32_t spSample = 0;

  while (1)
  {
    ++g_counter;                            // watch this variable
    spSample = readSp();                    // compare with SP register / stack depth

    switch (g_state)
    {
      case State::Init:
        fillBuffer(static_cast<uint8_t>(g_counter));
        g_state = State::Fill;
        break;

      case State::Fill:
        ringPush(g_ring, g_counter * g_constTable[g_counter & 7u]);
        if (g_ring.count == 8u)
        {
          g_state = State::Process;
        }
        break;

      case State::Process:
        bubbleSort(g_buffer, sizeof(g_buffer));
        lastChecksum = checksum(g_buffer, sizeof(g_buffer));
        while (ringPop(g_ring, popped))
        {
          updateStats(popped);
        }
        g_state = State::Verify;
        break;

      case State::Verify:
        movePoint(p, 1, 2);                 // step into this
        if (g_counter % 16 == 0)
        {
          swapPoints(&p, &q);
        }
        (void)timedWorkload();
        g_state = State::Idle;
        break;

      case State::Idle:
      default:
        if (g_counter % 10 == 0)
        {
          sum = add(sum, static_cast<int>(fact));   // conditional breakpoint spot
          g_watched = sum;                           // data breakpoint (write) spot
        }
        if (g_counter % 64 == 0)
        {
          matrixDemo(static_cast<int32_t>(g_counter));
        }
        g_state = State::Init;
        break;
    }

    (void)lastChecksum;
  }

  return 0;
}
