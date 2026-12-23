/* cf-test
purpose = "Use the named object to call another explicit object member"
clauses = ["dcl.fct","class.mfct.non.static"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int f(this S &a) { return a.x; }
  int g(this S &s) { return s.f(); }
};
int main() {
  S s{42};
  return s.g();
}
