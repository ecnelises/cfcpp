/* cf-test
purpose = "Preserve the declared reference type of a variable specialization."
clauses = ["temp.arg.template", "dcl.type.decltype"]
mode = "run"
result = 42
years = [26]
*/
int n = 40;
template <class> int &ref = n;
template <template <class> auto V> void add() {
  decltype(V<int>) r = n;
  r += 2;
}
int main() {
  add<ref>();
  return n;
}
