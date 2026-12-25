/* cf-test
purpose = "Enforce narrowing checks when lazily instantiating a braced default member initializer on an aggregate class template."
clauses = ["temp.inst", "dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template <int N> struct Bad {
  unsigned value{N};
};
int main() {
  Bad<-1> b{}; // cf-fail
  return int(b.value);
}
