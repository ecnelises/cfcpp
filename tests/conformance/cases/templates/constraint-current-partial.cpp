/* cf-test
purpose = "The injected name in a partial specialization denotes its pattern."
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
    requires A<X>
  {
    return 1;
  }
  int f() const
    requires(A<X<T *>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int *>;
  return Instance{}.f();
}
