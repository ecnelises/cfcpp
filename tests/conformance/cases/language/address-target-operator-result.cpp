/* cf-test
purpose = "Match a target return with an independent fixed parameter type."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class R> R twice(int x) { return 2 * x; }
struct C {
  int operator<<(int (*p)(int)) { return p(21); }
};
int main() { return C{} << twice; }
