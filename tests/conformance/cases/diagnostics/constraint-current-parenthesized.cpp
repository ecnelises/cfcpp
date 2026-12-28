/* cf-test
purpose = "Parenthesizing a constant template parameter breaks current-instantiation equivalence."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<int N> struct X {
  using P = int[N];
  int f() const
    requires A<typename X<(N)>::P>
  {
    return 1;
  }
  int f() const
    requires(A<int[N]> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<4>;
  return Instance{}.f(); // cf-fail
}
