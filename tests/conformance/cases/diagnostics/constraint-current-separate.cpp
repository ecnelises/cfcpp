/* cf-test
purpose = "Keep two member aliases bound to different enclosing slots."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T, class U> struct X {
  using P = T;
  using Q = U;
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<X::Q> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, int>;
  return Instance{}.f(); // cf-fail
}
