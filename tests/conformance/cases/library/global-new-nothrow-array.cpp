/* cf-test
purpose = "Pair the nothrow array forms."
clauses = ["new.delete.array"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  auto p = ::operator new[](32, std::nothrow);
  if (!p)
    return 1;
  ::operator delete[](p, std::nothrow);
  return 42;
}
