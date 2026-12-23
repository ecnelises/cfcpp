/* cf-test
purpose = "A conversion yielding an lvalue uses the nontrivial copy constructor."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Target {
  int x;
  Target(int i) : x(i) {}
  Target(const Target &o) : x(o.x + 1) {}
};
struct Source {
  operator Target &() { return t; }
  Target t{41};
};
int main() {
  Source s;
  Target t(s);
  return t.x;
}
