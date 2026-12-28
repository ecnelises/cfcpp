/* cf-test
purpose = "Keep an injected member alias distinct from a coincidentally equal fixed type."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<int> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f(); // cf-fail
}
