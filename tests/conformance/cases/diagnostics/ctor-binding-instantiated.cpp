/* cf-test
purpose = "Check a dependent reference member initializer when its constructor is instantiated."
clauses = ["class.base.init", "temp.inst"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
template<class T> struct A {
  const T &r;
  A() : r(T{}) {} // cf-fail
};
int main() {
  A<int> a;
  return 0;
}
