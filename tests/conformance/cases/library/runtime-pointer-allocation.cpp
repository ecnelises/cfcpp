/* cf-test
purpose = "Allocate and release memory using imported C function pointers."
clauses = ["expr.call", "cstdlib.syn", "c.malloc"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdlib>
int main() {
  auto allocate = &std::calloc;
  auto resize = &std::realloc;
  auto release = &std::free;
  auto p = static_cast<unsigned char *>(allocate(4, 1));
  if (!p || p[3])
    return 1;
  p[2] = 42;
  auto q = static_cast<unsigned char *>(resize(p, 8));
  if (!q)
    return 2;
  int n = q[2];
  release(q);
  return n;
}
