/* cf-test
purpose = "An explicit conversion to the target class is unavailable during copy initialization."
clauses = ["over.match.copy"]
mode = "diagnose"
code = "E.overload.none"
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
  Target t = s; // cf-fail
  return t.x;
}
