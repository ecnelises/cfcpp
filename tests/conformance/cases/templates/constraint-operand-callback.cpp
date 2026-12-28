/* cf-test
purpose = "Qualify a pointer alias within a reference parameter of a callback."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires C<sizeof(void (*)(const P &))>
  {
    return 1;
  }
  int f() const
    requires(C<sizeof(void (*)(T *const &))> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
