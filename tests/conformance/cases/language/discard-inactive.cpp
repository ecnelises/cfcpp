/* cf-test
purpose = "A discarded lvalue naming an inactive union member does not read it."
clauses = ["expr.context", "class.union"]
mode = "run"
result = 42
*/
union U {
  int first;
  int second;
};
constexpr int f() {
  U u{42};
  (void)u.second;
  return (u.second, u.first);
}
static_assert(f() == 42);
int main() { return f(); }
