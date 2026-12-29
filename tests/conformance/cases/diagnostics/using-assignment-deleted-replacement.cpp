/* cf-test
purpose = "A deleted derived declaration hides the matching base overload."
clauses = ["over.match.oper"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
  D &operator=(const Base &) = delete;
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  obj = src; // cf-fail
  return obj.n + obj.extra;
}
