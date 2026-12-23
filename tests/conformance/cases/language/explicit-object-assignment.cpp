/* cf-test
purpose = "Return the first operand by reference after assignment"
clauses = ["dcl.fct","over.oper"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  S &operator=(this S &s, int y) {
    s.x = y;
    return s;
  }
};
int main() {
  S s{0};
  s = 42;
  return s.x;
}
