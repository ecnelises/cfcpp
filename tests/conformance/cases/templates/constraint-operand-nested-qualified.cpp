/* cf-test
purpose = "Resolve a qualified alias inside a nested template-id."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class... T> struct Tag {};
template<int V>
concept C = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires C<sizeof(Tag<P>)>
  {
    return 1;
  }
  int f() const
    requires(C<sizeof(Tag<typename X<T>::P>)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
