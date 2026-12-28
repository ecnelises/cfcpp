/* cf-test
purpose = "Preserve a class template-id as the pattern of the enclosing expansion."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class... U>
concept Many = (... && (sizeof(U) > 0));
template<class T> struct Box {};
template<class... Ts> struct X {
  int f(int v) const
    requires Many<Box<Ts>...>
  {
    return 1;
  }
  int f(int v) const
    requires(Many<Box<int>, Box<char>> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y{}.f(0); // cf-fail
}
