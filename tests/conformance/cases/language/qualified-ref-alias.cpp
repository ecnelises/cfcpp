/* cf-test
purpose = "Retain the identity of a pointer when adding qualifications through a reference"
clauses = ["dcl.init.ref","conv.qual"]
mode = "run"
result = 42
*/
constexpr int test() {
  int a = 1, b = 42;
  int *p = &a;
  const int *const &r = p;
  p = &b;
  return *r;
}
static_assert(test() == 42);
int main() { return test(); }
