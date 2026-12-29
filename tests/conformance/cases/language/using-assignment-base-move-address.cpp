/* cf-test
purpose = "Select the base rvalue overload by parameter type."
clauses = ["over.over"]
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
  Base src{20};
  D obj{{0}, 22};
  using Op = Base &(Base::*)(Base &&);
  Op op = &D::operator=;
  (obj.*op)(static_cast<Base &&>(src));
  return obj.n + obj.extra;
}
