/* cf-test
purpose = "Two names for the same inherited assignment yield equal addresses."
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
  Op a = &D::operator=;
  Op b = &Base::operator=;
  if (a != b)
    return 1;
  (obj.*a)(src);
  return obj.n + obj.extra;
}
