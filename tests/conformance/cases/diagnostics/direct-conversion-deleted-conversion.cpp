/* cf-test
purpose = "Reject initialization from a deleted conversion function."
clauses = ["over.match.ctor","class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Target {
  int x;
  Target(int i) : x(i) {}
};
struct Source {
  operator Target() const = delete;
};
int main() {
  Source s;
  Target t(s); // cf-fail
  return t.x;
}
