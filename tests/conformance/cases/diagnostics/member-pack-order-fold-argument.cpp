/* cf-test
purpose = "A fold over named parameters rejects a wide element."
clauses = ["temp.variadic", "temp.constr.decl"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... Ts> struct X {
  void f(Ts... args) const
    requires((sizeof(args) < 8) && ...)
  {}
};
int main() {
  X<int, long long>{}.f(0, 1); // cf-fail
  return 0;
}
