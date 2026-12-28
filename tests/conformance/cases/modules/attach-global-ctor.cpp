/* cf-test
purpose = "Construct a specialization named before the class template supplied an explicit constructor."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_ctor.cppm"]
mode = "run"
result = 42
*/
import attach_global_ctor;
A<int> *p = nullptr;
template<class U> struct A {
  U v;
  explicit A(U z) : v(z) {}
};
int main() {
  A<int> a{42};
  p = &a;
  return p->v;
}
