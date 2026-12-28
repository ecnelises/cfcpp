/* cf-test
purpose = "An otherwise empty pack does not satisfy a nonempty class pack requirement."
clauses = ["temp.variadic", "temp.constr.decl"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T>
concept Narrow = ((sizeof(T) < 8) && ...);
template<class... Ts> struct X {
  void f()
    requires(sizeof...(Ts) > 0) && Narrow<Ts...>
  {}
};
int main() {
  X<>{}.f(); // cf-fail
  return 0;
}
