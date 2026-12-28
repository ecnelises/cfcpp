/* cf-test
purpose = "A default argument containing a requires-expression does not hide the trailing clause."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T>
concept Narrow = ((sizeof(T) < 8) && ...);
template<class... Ts> struct X {
  void f(bool ok = requires(Ts... args) { (args + ...); }) const
    requires Narrow<Ts...>
  {}
};
int main() {
  X<int, long long>{}.f(); // cf-fail
  return 0;
}
