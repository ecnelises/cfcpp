/* cf-test
purpose = "A reference constructor requiring a standard conversion takes priority."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Source;
struct Target {
  int x;
  Target(const Source &) : x(42) {}
  Target(int i) : x(i) {}
};
struct Source {
  operator Target() const { return Target{1}; }
};
int main() {
  Source s;
  Target t(s);
  return t.x;
}
