/* cf-test
purpose = "Keep two successful allocations of size zero distinct."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  auto x = ::operator new(0);
  auto y = ::operator new(0);
  int n = x && y && x != y ? 42 : 1;
  ::operator delete(x);
  ::operator delete(y);
  return n;
}
