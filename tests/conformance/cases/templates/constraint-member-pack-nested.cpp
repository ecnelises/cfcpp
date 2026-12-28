/* cf-test
purpose = "Preserve a nested application in each expanded argument."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class... T> struct X {
  using P = Tag<Tag<T>...>;
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<Tag<T>...>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
