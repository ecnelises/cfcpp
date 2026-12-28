/* cf-test
purpose = "Attach a static data member definition to the completed global primary."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_member.cppm"]
mode = "run"
result = 42
*/
import attach_global_member;
template<class U> struct A {
  U v;
  static int x;
};
template<class T> int A<T>::x = 2;
int main() {
  A<int> a{40};
  return a.v + a.x;
}
