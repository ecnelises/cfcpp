/* cf-test
purpose = "Keep the first alias distinct from the second parameter with equal arguments."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T, class U> struct X {
  using P = T;
  int f() const
    requires A<X::P>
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
  return Instance{}.f(); // cf-fail
}
