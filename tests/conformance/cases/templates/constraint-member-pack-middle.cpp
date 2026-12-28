/* cf-test
purpose = "Separate a dependent expansion from fixed arguments on each side."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class... T> struct X {
  using P = Tag<int, T..., char>;
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<int, T..., char>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
