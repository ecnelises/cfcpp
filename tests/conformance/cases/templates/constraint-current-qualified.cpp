/* cf-test
purpose = "Apply qualifiers after selecting the current member type."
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
    requires A<const typename X<T>::P *>
  {
    return 1;
  }
  int f() const
    requires(A<const T *> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
