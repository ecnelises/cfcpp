/* cf-test
purpose = "Identify the same member pointer via injection and a template-id."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using F = T(T);
  int f() const
    requires A<X::F X::*>
  {
    return 1;
  }
  int f() const
    requires(A<T (X<T>::*)(T)> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
