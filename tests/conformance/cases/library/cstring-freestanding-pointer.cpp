/* cf-test
purpose = "Freestanding byte copies preserve stored pointer values."
clauses = ["cstring.syn"]
mode = "run"
result = 42
*/
#include <cstring>
int main() {
  int n = 42;
  int *p = &n, *q = nullptr;
  std::memcpy(&q, &p, sizeof(p));
  return *q;
}
