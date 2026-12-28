/* cf-test
purpose = "Preserve the first slot when both class parameters have the same argument."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T, class U> struct X {
  using P = T;
  int f() const
    requires A<typename X<T, U>::P>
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
  using Instance = X<int, int>;
  return Instance{}.f();
}
