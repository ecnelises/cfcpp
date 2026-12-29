/* cf-test
purpose = "Prefer the non-template base assignment when both bindings are exact."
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
  template<class T> D &operator=(const T &) {
    n = 1;
    return *this;
  }
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  obj = src;
  return obj.n + obj.extra;
}
