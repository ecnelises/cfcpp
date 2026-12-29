/* cf-test
purpose = "Convert an inherited assignment pointer to a derived member pointer."
clauses = ["over.over", "conv.mem"]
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
  using Op = Base &(D::*)(const Base &);
  Op op = &D::operator=;
  (obj.*op)(src);
  return obj.n + obj.extra;
}
