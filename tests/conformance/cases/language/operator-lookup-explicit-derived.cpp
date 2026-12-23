/* cf-test
purpose = "Deduce the derived receiver for an inherited explicit object operator."
clauses = ["class.member.lookup","dcl.fct"]
mode = "run"
result = 42
years = [23,26]
*/
struct B {
  template <class Self> int operator+(this Self &self, int x) {
    return self.n + x;
  }
};
struct D : B {
  int n = 40;
};
int main() {
  D d;
  return d + 2;
}
