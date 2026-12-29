/* cf-test
purpose = "Select the base overload for an instance of a sibling class."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
};
int main() {
  D obj{{0}, 22};
  struct Source : Base {};
  Source s{{20}};
  obj = s;
  return obj.n + obj.extra;
}
