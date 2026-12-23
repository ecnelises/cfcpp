/* cf-test
purpose = "Ignore placement deallocation with a convertible but different parameter."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
alignas(int) unsigned char store[32];
struct S {
  S() { throw 42; }
  void *operator new(std::size_t, int) { return store; }
  void operator delete(void *, long) { ++count; }
};
int main() {
  try {
    new (1) S;
  } catch (int v) {
    return v + count;
  }
  return 1;
}
