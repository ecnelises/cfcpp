/* cf-test
purpose = "A dependent pointer query is not the target's pointer size literal."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires Count<sizeof(X::P)>
  {
    return 1;
  }
  int f() const
    requires(Count<8> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
