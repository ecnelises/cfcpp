/* cf-test
purpose = "A pointer to an array alias has a grouped declarator inside sizeof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T[4];
  int f() const
    requires Count<sizeof(P *)>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(T (*)[4])> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
