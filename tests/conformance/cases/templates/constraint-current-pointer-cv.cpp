/* cf-test
purpose = "Attach const to a pointer alias after resolving its class qualifier."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using Q = T *;
  int f() const
    requires A<const typename X::Q &>
  {
    return 1;
  }
  int f() const
    requires(A<T *const &> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
