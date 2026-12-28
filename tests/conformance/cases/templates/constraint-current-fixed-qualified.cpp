/* cf-test
purpose = "Fold a non-dependent decltype alias selected through a template-id."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using D = decltype(0);
  int f() const
    requires A<typename X<T>::D>
  {
    return 1;
  }
  int f() const
    requires(A<int> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
