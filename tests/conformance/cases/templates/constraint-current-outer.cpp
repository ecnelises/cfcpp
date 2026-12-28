/* cf-test
purpose = "A nested class can qualify a hidden outer alias with its template-id."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
  struct Y {
    using P = T *;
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
};

int main() {
  using Instance = X<int>::Y;
  return Instance{}.f();
}
