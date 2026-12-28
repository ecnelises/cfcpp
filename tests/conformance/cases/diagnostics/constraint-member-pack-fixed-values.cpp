/* cf-test
purpose = "Keep the supplied constants distinct from the unexpanded value pack."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<int...> struct Vals {};
template<int... N> struct X {
  using P = Vals<N...>;
  int f() const
    requires A<P>
  {
    return 1;
  }
  int f() const
    requires(A<Vals<4, 5>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<4, 5>;
  return Instance{}.f(); // cf-fail
}
