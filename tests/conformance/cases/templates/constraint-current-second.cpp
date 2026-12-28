/* cf-test
purpose = "Select the second class parameter through its own alias."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T, class U> struct X {
  using Q = U;
  int f() const
    requires A<typename X<T, U>::Q>
  {
    return 1;
  }
  int f() const
    requires(A<U> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, int>;
  return Instance{}.f();
}
