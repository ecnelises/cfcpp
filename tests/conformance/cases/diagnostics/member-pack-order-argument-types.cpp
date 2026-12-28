/* cf-test
purpose = "A trailing concept sees every type in the expanded function parameter list."
clauses = ["temp.variadic", "temp.constr.decl"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T>
concept Narrow = ((sizeof(T) < 8) && ...);
template<class... Ts> struct X {
  void f(Ts... args) const
    requires Narrow<decltype(args)...>
  {}
};
int main() {
  X<int, long long>{}.f(0, 1); // cf-fail
  return 0;
}
