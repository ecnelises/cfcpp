/* cf-test
purpose = "Ignore gaps and unnamed bit-fields while observing a signed zero change."
clauses = ["atomics.types.operations", "basic.types"]
mode = "run"
result = 42
*/
#include <atomic>
#include <cstring>
struct Part {
  char c;
  unsigned x : 2;
  unsigned : 6;
  unsigned y : 3;
  double d;
};
struct Inventory {
  Part entries[17];
};
void init(Inventory &v, int byte) {
  std::memset(&v, byte, sizeof(v));
  for (int i = 0; i < 17; ++i) {
    v.entries[i].c = 'a' + i;
    v.entries[i].x = 2;
    v.entries[i].y = 3;
    v.entries[i].d = -0.;
  }
}
int main() {
  Inventory a, b;
  init(a, 0xaa);
  init(b, 0x55);
  std::atomic<Inventory> x(a);
  if (!x.compare_exchange_strong(b, a))
    return 1;
  b.entries[16].d = 0.;
  if (x.compare_exchange_strong(b, a))
    return 2;
  b.entries[15].y = 4;
  if (x.compare_exchange_strong(b, a) || b.entries[15].y != 3)
    return 3;
  b.entries[10].c = 'z';
  if (x.compare_exchange_strong(b, a) || b.entries[10].c != 'k')
    return 4;
  return x.compare_exchange_weak(b, a) ? 42 : 5;
}
