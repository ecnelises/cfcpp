/* cf-test
purpose = "Call a static function on the type that shares the parameter name."
clauses = ["dcl.fct.default", "class.static.mfct"]
mode = "run"
result = 42
*/
struct E {
  static int g() { return 42; }
};
struct S {
  int f(int E = E::g()) { return E; }
};
int main() { return S{}.f(); }
