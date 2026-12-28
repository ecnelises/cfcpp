/* cf-test
purpose = "Keep both fixed types around the empty expansion of a typedef."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<class... T> struct X {
  typedef Tag<int, T..., char> P;
  int f() const
    requires A<P>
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
  using Instance = X<>;
  return Instance{}.f();
}
