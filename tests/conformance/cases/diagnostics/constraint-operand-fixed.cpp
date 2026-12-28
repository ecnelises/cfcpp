/* cf-test
purpose = "A concrete pointer operand does not equal a dependent pointer operand."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires Count<sizeof(typename X<T>::P)>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(int *)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
