/* cf-test
purpose = "Check an over-aligned request with a non-multiple byte count."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  auto a = std::align_val_t(128);
  auto p = ::operator new(77, a);
  int n = reinterpret_cast<std::size_t>(p) % 128;
  ::operator delete(p, 77, a);
  return n == 0 ? 42 : 1;
}
