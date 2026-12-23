/* cf-test
purpose = "Check aligned nothrow allocation and corresponding deallocation."
clauses = ["new.delete.array"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  auto a = std::align_val_t(256);
  auto p = ::operator new[](123, a, std::nothrow);
  if (!p)
    return 1;
  int n = reinterpret_cast<std::size_t>(p) % 256;
  ::operator delete[](p, a, std::nothrow);
  return n == 0 ? 42 : 1;
}
