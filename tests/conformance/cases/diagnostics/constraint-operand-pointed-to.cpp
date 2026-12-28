/* cf-test
purpose = "A pointer to const and a const pointer remain different type operands."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires Count<sizeof(const P)>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(const T *)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
