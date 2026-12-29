/* cf-test
purpose = "The unintroduced base operator is absent from an address overload set."
clauses = ["over.over"]
mode = "diagnose"
code = "E.member.address"
*/
struct Base {
  int n;
};
struct D : Base {
  int extra;
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  using Op = Base &(Base::*)(const Base &);
  Op op = &D::operator=; // cf-fail
  (obj.*op)(src);
  return obj.n + obj.extra;
}
