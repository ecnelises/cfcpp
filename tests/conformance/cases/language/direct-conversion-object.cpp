/* cf-test
purpose = "Initialize a destination class directly from an unrelated source's conversion."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Target {
  int x;
  Target(int n) : x(n) {}
};
struct Source {
  operator Target() const { return Target{42}; }
};
int main() {
  Source s;
  Target t(s);
  return t.x;
}
