/* cf-test
purpose = "Preserve the identity of two incomplete specializations through an import."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_several.cppm"]
mode = "run"
result = 42
*/
import attach_global_several;
A<int> *p = nullptr;
A<char> *q = nullptr;
template<class U> struct A {
  U v;
};
int main() {
  A<int> a{40};
  A<char> b{2};
  p = &a;
  q = &b;
  return p->v + q->v;
}
