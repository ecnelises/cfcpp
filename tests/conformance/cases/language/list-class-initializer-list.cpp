/* cf-test
purpose = "Compare viability of initializer list constructors for different classes."
clauses = ["over.ics.list","over.match.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct A {
  A(std::initializer_list<int>) {}
};
struct B {
  B(std::initializer_list<const char *>) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
