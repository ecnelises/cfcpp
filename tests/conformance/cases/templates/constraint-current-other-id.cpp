/* cf-test
purpose = "Equivalent arguments keep two uses of another specialization identical."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
  using Q = T *;
  int f() const
    requires A<typename X<T *>::P>
  {
    return 1;
  }
  int f() const
    requires(A<typename X<Q>::P> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
