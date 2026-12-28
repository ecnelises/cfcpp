/* cf-test
purpose = "Compose two pointer layers and top-level cv in alignof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.alignof", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires C<alignof(const P *)>
  {
    return 1;
  }
  int f() const
    requires(C<alignof(T *const *)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
