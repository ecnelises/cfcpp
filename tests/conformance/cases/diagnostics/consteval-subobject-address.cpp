/* cf-test
purpose = "Reject an immediate function address in a materialized class subobject."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
struct S {
  int (*f)(int);
};
consteval S get() { return S{twice}; }
int main() {
  auto obj = get(); // cf-fail
  return obj.f(21);
}
