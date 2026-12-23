/* cf-test
purpose = "Retry individual arguments when no list constructor is viable."
clauses = ["over.ics.list","over.match.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct A {
  A(std::initializer_list<int *>);
  A(int, int) {}
};
struct B {
  B(std::initializer_list<int *>) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
