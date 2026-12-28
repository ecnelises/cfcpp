/* cf-test
purpose = "Keep a genuine pointer overload after merging global template declarations."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_overload.cppm"]
mode = "run"
result = 42
*/
import attach_global_overload;
template<class T> int size(T);
template<class T> int size(T *p) { return *p + 1; }
int main() {
  int x = 41;
  return size(&x) + size(0);
}
