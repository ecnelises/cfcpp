/* cf-test
purpose = "An explicit conversion returning the destination class participates in direct initialization."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Target {
  int x;
  Target(int i) : x(i) {}
};
struct Source {
  explicit operator Target() const { return Target{42}; }
};
int main() {
  Source s;
  Target t(s);
  return t.x;
}
