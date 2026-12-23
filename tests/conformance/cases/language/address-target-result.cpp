/* cf-test
purpose = "Use a member operator function pointer parameter to deduce the result alone."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> T get() { return 42; }
struct A {
  int operator<<(int (*p)()) { return p(); }
};
int main() { return A{} << get; }
