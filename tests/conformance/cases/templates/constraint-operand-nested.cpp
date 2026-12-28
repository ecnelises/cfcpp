/* cf-test
purpose = "Compose a cv-qualified alias inside a template argument of sizeof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires Count<sizeof(Tag<const P>)>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(Tag<T *const>)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
