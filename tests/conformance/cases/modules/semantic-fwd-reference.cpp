/* cf-test
purpose = "Form a pending specialization with a void result and a reference argument."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_reference;
int early() {
  int i = 0;
  set(i);
  return i;
}
template<class U> void set(U &x) { x = 42; }
int main() { return early(); }
