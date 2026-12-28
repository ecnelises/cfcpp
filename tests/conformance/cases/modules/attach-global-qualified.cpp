/* cf-test
purpose = "Complete a specialization first named through a qualified namespace."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_qualified.cppm"]
mode = "run"
result = 42
*/
import attach_global_qualified;
ns::A<int> *p = nullptr;
namespace ns {
template<class U> struct A {
  U v;
};
} // namespace ns
int main() {
  ns::A<int> a{42};
  p = &a;
  return p->v;
}
