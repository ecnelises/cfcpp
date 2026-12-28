/* cf-test
purpose = "Match each pending call to the right one of two global function templates."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_overload.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_overload;
int run() {
  int n = 40;
  return value(2) + value(&n);
}
template<class U> int value(U x) { return x; }
template<class V> int value(V *p) { return *p; }
int main() { return run(); }
