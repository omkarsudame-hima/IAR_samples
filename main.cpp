
#include <cstdint>

volatile uint32_t g_counter = 0;

struct Point
{
  int x;
  int y;
};

static int add(int a, int b)
{
  return a + b;
}

static uint32_t factorial(uint32_t n)
{
  return (n <= 1) ? 1 : n * factorial(n - 1);
}

static void movePoint(Point &p, int dx, int dy)
{
  p.x = add(p.x, dx);
  p.y = add(p.y, dy);
}

int main()
{
  int values[5] = {1, 2, 3, 4, 5};
  int sum = 0;
  Point p = {0, 0};

  for (int i = 0; i < 5; ++i)
  {
    sum = add(sum, values[i]);
  }

  uint32_t fact = factorial(5);

  while (1)
  {
    ++g_counter;                 // watch this variable
    movePoint(p, 1, 2);          // step into this
    if (g_counter % 10 == 0)
    {
      sum = add(sum, (int)fact); // good spot for a conditional breakpoint
    }
  }

  return 0;
}
