/* cf-test
purpose = "A nested requirement checks the full pack of local parameter types."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T>
concept Narrow = ((sizeof(T) < 8) && ...);
template<class... Ts> struct X {
  void f() const
    requires requires(Ts... args) { requires Narrow<decltype(args)...>; }
  {}
};
int main() {
  X<int, long long>{}.f(); // cf-fail
  return 0;
}
