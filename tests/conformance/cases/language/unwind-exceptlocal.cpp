/* cf-test
purpose = "A local handler in a member destructor preserves the enclosing exception and uncaught count."
clauses = ["except.ctor","uncaught.exceptions"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
int n;
struct Member {
  ~Member() noexcept(false) {
    try {
      throw 11;
    } catch (int e) {
      n = std::uncaught_exceptions() + e;
    }
  }
};
struct A {
  Member m;
  ~A() noexcept(false) { throw 30; }
};
int main() {
  try {
    A a;
  } catch (int e) {
    return n + e;
  }
  return 1;
}
