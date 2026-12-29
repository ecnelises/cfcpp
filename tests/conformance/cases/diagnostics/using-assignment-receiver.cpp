/* cf-test
purpose = "Reject assignment to a const derived object."
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  const D &d = obj;
  d = src; // cf-fail
  return obj.n + obj.extra;
}
