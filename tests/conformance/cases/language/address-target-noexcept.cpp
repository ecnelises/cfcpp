/* cf-test
purpose = "Match a non-throwing target with a non-throwing specialization."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> T twice(T n) noexcept { return n * 2; }
struct A {
  int operator*(int (*p)(int) noexcept) { return p(21); }
};
int main() { return A{} * twice; }
