/* cf-test
purpose = "Rebind the earlier specialization when completing a primary with renamed parameters."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_pointer.cppm"]
mode = "run"
result = 42
*/
import attach_global_pointer;
A<int> *p = nullptr;
template<class U> struct A {
  U v;
};
int main() {
  A<int> a{42};
  p = &a;
  return p->v;
}
