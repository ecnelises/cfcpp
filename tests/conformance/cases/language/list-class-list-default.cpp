/* cf-test
purpose = "Permit a defaulted trailing parameter in an initializer list constructor."
clauses = ["over.ics.list","over.match.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct A {
  A(std::initializer_list<int>, int z = 1) {}
};
struct B {
  B(std::initializer_list<int>, int) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
