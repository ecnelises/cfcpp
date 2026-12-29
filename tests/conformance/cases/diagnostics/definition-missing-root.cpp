/* cf-test
purpose = "Global qualification bypasses the injected name of a global class template."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = typename ::X::P; // cf-fail
};
int main() { return 42; }
