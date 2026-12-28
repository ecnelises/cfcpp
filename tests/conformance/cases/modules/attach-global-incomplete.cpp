/* cf-test
purpose = "Preserve a pointer to an incomplete template specialization across its definition."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_incomplete.cppm"]
mode = "run"
result = 42
*/
import attach_global_incomplete;
A<int> *p = nullptr;
template<class T> struct A {
  T data;
};
int main() {
  A<int> a{42};
  p = &a;
  return p->data;
}
