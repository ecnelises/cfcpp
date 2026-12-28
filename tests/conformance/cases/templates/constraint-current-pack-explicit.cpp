/* cf-test
purpose = "Recognize a current specialization written with a pack expansion."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class... T> struct X {
  using P = Tag<T...>;
  int f() const
    requires A<typename X<T...>::P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T...>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
