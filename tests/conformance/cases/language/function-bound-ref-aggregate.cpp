/* cf-test
purpose = "Initialize a reference member of an aggregate from an overload set."
clauses = ["over.over", "dcl.init.aggr"]
mode = "run"
result = 42
*/
template<class T> T f() { return 42; }
struct A {
  int (&r)();
};
int main() {
  A a{f};
  return a.r();
}
