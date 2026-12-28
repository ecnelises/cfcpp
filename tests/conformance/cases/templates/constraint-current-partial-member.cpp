/* cf-test
purpose = "A current partial specialization can qualify its own alias."
clauses = ["temp.constr.atomic", "temp.dep.type", "temp.spec.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.constr.atomic", "temp.dep.type", "temp.class.spec"]
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
};
template<class T> struct X<T *> {
  using P = T;
  int f() const
    requires A<typename X<T *>::P>
  {
    return 1;
  }
  int f() const
    requires(A<T> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int *>;
  return Instance{}.f();
}
