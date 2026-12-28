/* cf-test
purpose = "Preserve expansion of a constant parameter pack in a member alias."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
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
    requires(A<Vals<N...>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<4, 5>;
  return Instance{}.f();
}
