/* cf-test
purpose = "Keep the two occurrences of a pack in the same alias."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class... T> struct X {
  using P = Tag<T..., T...>;
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T..., T...>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
