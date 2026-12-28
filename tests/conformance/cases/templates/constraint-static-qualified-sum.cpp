/* cf-test
purpose = "Compose arithmetic after resolving a qualified static member."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int Q = sizeof(T);
  int f() const
    requires C<X::Q + 1>
  {
    return 1;
  }
  int f() const
    requires(C<Q + 1> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
