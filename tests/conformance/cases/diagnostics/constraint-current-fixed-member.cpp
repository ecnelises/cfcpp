/* cf-test
purpose = "A non-dependent member type stays distinct from a class parameter."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using I = int;
  int f() const
    requires A<X::I>
  {
    return 1;
  }
  int f() const
    requires(A<T> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f(); // cf-fail
}
