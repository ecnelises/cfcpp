/* cf-test
purpose = "A class with an initializer-list constructor accepts an empty list"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
#include <initializer_list>
struct A {
  int n;
  A(std::initializer_list<int> l) : n(l.size() + 42) {}
};
struct B {
  B(int) {}
};
int f(A a) { return a.n; }
int f(B) { return 0; }
int main() { return f({}); }
