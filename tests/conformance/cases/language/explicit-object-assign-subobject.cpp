/* cf-test
purpose = "Use a member with an explicit object during implicit enclosing copy assignment"
clauses = ["dcl.fct","class.copy.assign"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  S &operator=(this S &s, const S &b) {
    s.x = b.x + 2;
    return s;
  }
};
struct P {
  S s;
};
int main() {
  P a{{1}}, b{{40}};
  a = b;
  return a.s.x;
}
