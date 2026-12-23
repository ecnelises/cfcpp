/* cf-test
purpose = "Reject an address of the specialization that became immediate."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
template <class T> constexpr int f(T t) { return twice(t); }
int (*p)(int) = &f<int>; // cf-fail
