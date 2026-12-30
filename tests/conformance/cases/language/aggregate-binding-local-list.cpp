/* cf-test
purpose = "Keep a list member alive in an automatic object."
clauses = ["dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
int live;
struct D {
  int v;
  D(int x) : v(x) { ++live; }
  ~D() { --live; }
};
struct A {
  std::initializer_list<D> ds;
};
int main() {
  A a{{42, 3}};
  if (live != 2)
    return 1;
  return a.ds.begin()->v;
}
