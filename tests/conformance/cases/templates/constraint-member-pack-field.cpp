/* cf-test
purpose = "An alias in a constraint and an expanded data member share the parameter scope."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class... T> struct X {
  using P = Tag<T...>;
  Tag<T...> data;
  int f() const
    requires A<P>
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
