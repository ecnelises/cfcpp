/* cf-test
purpose = "A deleted rvalue overload leaves the lvalue candidate callable."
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
  D &operator=(Base &&) = delete;
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  obj = src;
  return obj.n + obj.extra;
}
