/* cf-test
purpose = "An unresolved left operand gets its function target from the free operator."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
struct A {
  int x;
};
template <class T> T f(T v) { return v + 1; }
int operator|(int (*p)(int), A a) { return p(a.x); }
int main() { return f | A{41}; }
