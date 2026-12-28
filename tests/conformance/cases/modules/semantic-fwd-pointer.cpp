/* cf-test
purpose = "Deduce a pointer element in a call before the definition and bind the call to the completed specialization."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_pointer;
int early(int *n) { return read(n); }
template<class U> int read(U *p) { return int(*p); }
int main() {
  int n = 42;
  return early(&n);
}
