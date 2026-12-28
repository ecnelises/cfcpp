/* cf-test
purpose = "Use a member of the completed specialization through a previously declared pointer."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_method.cppm"]
mode = "run"
result = 42
*/
import attach_global_method;
A<int> *p = nullptr;
template<class U> struct A {
  U v;
  U get() const { return v; }
};
int main() {
  A<int> a{42};
  p = &a;
  return p->get();
}
