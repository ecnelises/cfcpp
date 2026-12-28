/* cf-test
purpose = "A saved exception pointer preserves the statically thrown type for later virtual adjustment."
clauses = ["except.handle", "propagation", "conv.ptr"]
mode = "run"
result = 42
*/
#include <exception>
struct A {
  int v = 42;
};
struct X {
  int b;
};
struct D : X, virtual A {};
int main() {
  D d;
  std::exception_ptr p;
  try {
    throw &d;
  } catch (...) {
    p = std::current_exception();
  }
  try {
    std::rethrow_exception(p);
  } catch (A *const &a) {
    return a == static_cast<A *>(&d) ? a->v : 2;
  } catch (...) {
    return 1;
  }
}
