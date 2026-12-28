/* cf-test
purpose = "Select a non-dependent decltype alias through the injected class."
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
    requires A<X::D>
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
