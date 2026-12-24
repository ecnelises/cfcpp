/* cf-test
purpose = "Use the unique non-static member by name."
clauses = ["basic.scope.scope", "class.member.lookup"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int _ = 42;
  int f() { return _; }
};
int main() {
  X x;
  return x.f();
}
