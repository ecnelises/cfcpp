/* cf-test
purpose = "Accept a pointer reference and a user-defined offset in one assignment."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct V {
  int *p;
  operator int *&() { return p; }
};
struct Off {
  operator int() const { return 1; }
};
int main() {
  int a[] = {0, 42};
  V v{a};
  v += Off{};
  return *v.p;
}
