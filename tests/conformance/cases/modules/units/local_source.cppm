export module local_source;
static int value = 40;
static int read() { return value; }
static int select(int) { return -1; }
int select(long) { return 42; }
static int hidden(int n) { return n + value; }
namespace {
  int extra() { return 7; }
  struct Token { int n; };
}
int shared() { return read(); }
export int inspect();
