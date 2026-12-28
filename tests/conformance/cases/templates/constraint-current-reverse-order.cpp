/* cf-test
purpose = "Apply the same projection when the alias occurs only on the stronger candidate."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
  int f() const
    requires A<T>
  {
    return 1;
  }
  int f() const
    requires(A<typename X<T>::P> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
