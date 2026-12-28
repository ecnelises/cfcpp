/* cf-test
purpose = "Write through a pointer formed before the class template supplied its member body."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_write.cppm"]
mode = "run"
result = 42
*/
import attach_global_write;
A<int> *p = nullptr;
template<class U> struct A {
  U v;
  void set(U z) { v = z; }
};
int main() {
  A<int> a{};
  p = &a;
  p->set(42);
  return p->v;
}
