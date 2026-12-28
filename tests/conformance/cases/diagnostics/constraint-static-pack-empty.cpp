/* cf-test
purpose = "An empty expansion still makes the original pack length dependent."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class... T> struct X {
  static constexpr int Q = sizeof...(T) + 1;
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
  using Y = X<>;
  return Y{}.f(); // cf-fail
}
