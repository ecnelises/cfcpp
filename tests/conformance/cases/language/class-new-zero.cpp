/* cf-test
purpose = "Pass the full size to class delete for an empty array."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int n;
struct S {
  ~S() { ++n; }
  void operator delete[](void *p, std::size_t size) {
    n += 42;
    ::operator delete[](p);
  }
};
int main() {
  auto p = new S[0];
  delete[] p;
  return n;
}
