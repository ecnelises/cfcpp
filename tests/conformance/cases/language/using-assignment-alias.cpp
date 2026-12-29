/* cf-test
purpose = "Update the subobject through the deduced assignment result."
clauses = ["namespace.udecl"]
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
  auto &r = (obj = src);
  r.n += 1;
  --obj.extra;
  return obj.n + obj.extra;
}
