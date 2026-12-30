/* cf-test
purpose = "Retain the backing array of a thread-local list member."
clauses = ["dcl.init.list", "basic.stc.thread"]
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
thread_local A a{{9, 42}};
int main() {
  auto n = a.ds.size();
  if (live != 2 || n != 2)
    return 1;
  return a.ds.begin()[1].v;
}
