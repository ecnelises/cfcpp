/* cf-test
purpose = "Look up the unscoped enumeration in the class and the enumerator in that enumeration."
clauses = ["expr.ref", "dcl.enum", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct Mode {
  enum Estimate : int { disabled = 42, enabled };
};
int main() {
  Mode m;
  if (m.Estimate::enabled != 43) return 1;
  return (&m)->Estimate::disabled;
}
