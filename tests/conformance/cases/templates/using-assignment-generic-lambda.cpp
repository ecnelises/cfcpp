/* cf-test
purpose = "Preserve the base reference returned inside a generic lambda."
clauses = ["temp.inst", "expr.prim.lambda"]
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
  auto assign = [&](const auto &b) -> Base & { return obj = b; };
  if (&assign(src) != &obj)
    return 1;
  return obj.n + obj.extra;
}
