/* cf-test
purpose = "Retain the nontrivial elements of an initializer_list member in static storage."
clauses = ["dcl.init.list", "class.temporary"]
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
A a{{42, 3}};
int main() {
  if (live != 2)
    return 1;
  return a.ds.begin()->v;
}
