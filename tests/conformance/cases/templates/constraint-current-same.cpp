/* cf-test
purpose = "Compare the short and explicit qualifiers of the same member."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<X<T>::P> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
