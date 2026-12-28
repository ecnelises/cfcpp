/* cf-test
purpose = "Distinguish an empty pack in a typedef from an explicit empty list."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<class... T> struct X {
  typedef Tag<T...> P;
  int f() const
    requires A<P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<>;
  return Instance{}.f(); // cf-fail
}
