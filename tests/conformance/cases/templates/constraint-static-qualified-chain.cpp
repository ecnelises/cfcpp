/* cf-test
purpose = "A second static member remains the same entity inside a larger expression."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int Q = sizeof(T);
  static constexpr int R = X::Q;
  int f() const
    requires C<R + 1>
  {
    return 1;
  }
  int f() const
    requires(C<X::R + 1> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
