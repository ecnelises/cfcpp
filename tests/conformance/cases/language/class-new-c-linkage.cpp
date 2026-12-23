/* cf-test
purpose = "Permit one custom C linkage overload with a distinct signature."
clauses = ["dcl.link","expr.new"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
extern "C" void *operator new(std::size_t n, int a) {
  count = a;
  return ::operator new(n);
}
int main() {
  auto p = new (40) int(2);
  int x = *p;
  delete p;
  return count + x;
}
