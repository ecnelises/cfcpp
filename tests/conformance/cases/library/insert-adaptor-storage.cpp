/* cf-test
purpose = "Take the insertion position type from range access for a user-defined buffer"
clauses = ["inserter","insert.iter.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct Buffer {
  using value_type = int;
  int a[3] = {1, 0, 0};
  int n = 1;
  int *begin() { return a; }
  int *end() { return a + n; }
  int *insert(int *i, int v) {
    for (int *p = end(); p != i; --p)
      *p = p[-1];
    *i = v;
    ++n;
    return i;
  }
};
int main() {
  Buffer b;
  auto out = std::inserter(b, b.begin());
  *out++ = 20;
  *out++ = 22;
  return b.a[2] == 1 ? b.a[0] + b.a[1] : 0;
}
