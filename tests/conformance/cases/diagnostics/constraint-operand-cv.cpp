/* cf-test
purpose = "The query's operand type retains top-level cv even for equal sizes."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires C<sizeof(const P)>
  {
    return 1;
  }
  int f() const
    requires(C<sizeof(P)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
