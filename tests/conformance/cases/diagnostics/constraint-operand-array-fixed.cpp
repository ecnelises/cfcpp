/* cf-test
purpose = "Preserve a dependent constant as a subscript in the operand type."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int Q = sizeof(T);
  int f() const
    requires C<sizeof(T[Q])>
  {
    return 1;
  }
  int f() const
    requires(C<sizeof(T[4])> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
