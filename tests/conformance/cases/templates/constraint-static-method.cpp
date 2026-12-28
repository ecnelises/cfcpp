/* cf-test
purpose = "Compare a method template's qualified and unqualified class constants."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int Q = sizeof(T);
  template<class U>
  int f() const
    requires C<X::Q>
  {
    return 1;
  }
  template<class U>
  int f() const
    requires(C<Q> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f<int>();
}
