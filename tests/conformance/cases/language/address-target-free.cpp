/* cf-test
purpose = "A non-member operator supplies the function template target."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
struct A {
  int x;
};
template <class T> T f(T v) { return v + 1; }
int operator|(A a, int (*p)(int)) { return p(a.x); }
int main() { return A{41} | f; }
