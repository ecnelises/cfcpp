/* cf-test
purpose = "Normalize the right operand of a sum containing sizeof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires Count<1 + sizeof(const P)>
  {
    return 1;
  }
  int f() const
    requires(Count<1 + sizeof(T *const)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
