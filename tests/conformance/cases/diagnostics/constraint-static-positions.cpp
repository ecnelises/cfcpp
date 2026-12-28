/* cf-test
purpose = "A different order of class arguments does not identify the same dependent variable."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class T, class U> struct X {
  static constexpr int Q = sizeof(T);
  int f() const
    requires C<X<T, U>::Q>
  {
    return 1;
  }
  int f() const
    requires(C<X<U, T>::Q> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int, int>;
  return Y{}.f(); // cf-fail
}
