/* cf-test
purpose = "The primary with a different argument is outside the current partial specialization."
clauses = ["temp.constr.atomic", "temp.dep.type", "temp.spec.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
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
    requires A<typename X<T>::P>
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
  return Instance{}.f(); // cf-fail
}
