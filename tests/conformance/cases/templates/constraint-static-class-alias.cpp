/* cf-test
purpose = "Select a dependent static member through an alias of the class."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int Q = sizeof(T);
  using Self = X;
  int f() const
    requires C<Self::Q>
  {
    return 1;
  }
  int f() const
    requires(C<Q> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
