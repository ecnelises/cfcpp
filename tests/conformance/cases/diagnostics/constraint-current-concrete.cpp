/* cf-test
purpose = "An injected name keeps its own template parameter in a mapping."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  int f() const
    requires A<X>
  {
    return 1;
  }
  int f() const
    requires(A<X<int>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f(); // cf-fail
}
