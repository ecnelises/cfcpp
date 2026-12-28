/* cf-test
purpose = "Find a pointer partial specialization added after the global primary was imported."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_partial.cppm"]
mode = "run"
result = 42
*/
import attach_global_partial;
template<class U> struct A {
  int v;
};
template<class U> struct A<U *> {
  int x;
};
int main() { return A<int *>{42}.x; }
