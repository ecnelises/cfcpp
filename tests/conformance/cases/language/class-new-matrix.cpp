/* cf-test
purpose = "Preserve inner array type in allocation and deletion."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int n;
struct X {
  int v;
};
int main() {
  auto p = new X[2][3]{};
  p[1][1].v = 42;
  int q = p[1][1].v;
  delete[] p;
  return q;
}
