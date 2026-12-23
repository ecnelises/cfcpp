/* cf-test
purpose = "Do not chain an explicit scalar conversion and a converting constructor."
clauses = ["over.match.ctor","class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Target {
  int x;
  Target(int i) : x(i) {}
};
struct Source {
  explicit operator int() const { return 42; }
};
int main() {
  Source s;
  Target t(s); // cf-fail
  return t.x;
}
