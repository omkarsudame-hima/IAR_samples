

#include <cstdint>

struct UartRegs
{
  volatile uint32_t status;
  volatile uint32_t data;
};

UartRegs g_uart = {0x2u, 0u};

constexpr uint32_t UART_RXNE = 1u << 0;
constexpr uint32_t UART_ORE  = 1u << 3;

// ---- Application data ------------------------------------------------------
uint8_t  g_samples[8] = {60, 70, 80, 90, 100, 110, 120, 130};
volatile uint32_t g_counter = 0;
volatile uint32_t g_errors  = 0;


static uint8_t addSample(uint8_t total, uint8_t sample)
{
  uint8_t result = total + sample;
  return result;
}

static uint8_t accumulate(const uint8_t *data, uint8_t count)
{
  uint8_t total = 0;
  for (uint8_t i = 0; i < count; ++i)
  {
    total = addSample(total, data[i]);
  }
  return total;
}

static uint8_t processSamples()
{
  uint8_t total = accumulate(g_samples, sizeof(g_samples));
  return total;
}


static void pollUart()
{
  uint32_t status = g_uart.status;
  if (status & UART_ORE)
  {
    ++g_errors;
    g_uart.status = status & ~UART_ORE;
  }
  if (status & UART_RXNE)
  {
    uint32_t byte = g_uart.data;
    g_uart.status = status & ~UART_RXNE;
    (void)byte;
  }
}


int main()
{
  while (1)
  {
    ++g_counter;

    uint8_t result = processSamples();
    pollUart();


    (void)result;
  }

  return 0;
}
