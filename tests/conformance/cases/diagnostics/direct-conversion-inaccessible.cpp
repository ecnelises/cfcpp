/* cf-test
purpose = "A direct class conversion cannot bypass access control."
clauses = ["over.match.ctor","class.conv.fct"]
mode = "diagnose"
code = "E.member.access"
*/
struct Target {
  int x;
  Target(int i) : x(i) {}
};
class Source {
  operator Target() const { return Target{42}; }
};
int main() {
  Source s;
  Target t(s); // cf-fail
  return t.x;
}
