/* cf-test
purpose = "Deduce template parameters for an inherited operator."
clauses = ["class.member.lookup","over.match.oper"]
mode = "run"
result = 42
*/
struct B {
  template <class T> int operator+(T t) const { return 40 + t; }
};
struct D : B {};
int main() {
  D d;
  return d + 2;
}
