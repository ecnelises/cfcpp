/* cf-test
purpose = "Retain both the initializer_list object and its backing array through a static reference."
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
const auto &a = std::initializer_list<D>{42, 3};
int main() {
  if (live != 2)
    return 1;
  return a.begin()->v;
}
