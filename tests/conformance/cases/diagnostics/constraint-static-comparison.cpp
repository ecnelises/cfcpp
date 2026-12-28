/* cf-test
purpose = "Retain a value-dependent comparison even if both operands have the same spelling."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr bool Q = (sizeof(T) == sizeof(T));
  int f() const
    requires C<Q>
  {
    return 1;
  }
  int f() const
    requires(C<1> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
