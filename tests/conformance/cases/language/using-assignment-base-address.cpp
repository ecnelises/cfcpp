/* cf-test
purpose = "Form and invoke the address of the implicit base copy."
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
  using Op = Base &(Base::*)(const Base &);
  Op op = &Base::operator=;
  (obj.*op)(src);
  return obj.n + obj.extra;
}
