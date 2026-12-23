/* cf-test
purpose = "Supply the matching byte count when releasing array storage."
clauses = ["new.delete.array"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  auto p = ::operator new[](100);
  auto x = new (p) int(42);
  int n = *x;
  ::operator delete[](p, std::size_t(100));
  return n;
}
