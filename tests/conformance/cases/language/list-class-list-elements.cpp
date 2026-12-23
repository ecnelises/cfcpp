/* cf-test
purpose = "Permit class conversions inside an initializer list constructor."
clauses = ["over.ics.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct X {
  X(int) {}
};
struct A {
  A(std::initializer_list<X>) {}
};
struct B {
  B(int *) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
