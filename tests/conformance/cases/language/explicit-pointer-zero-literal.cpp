/* cf-test
purpose = "Convert the literal zero to the type of nullptr."
clauses = ["expr.reinterpret.cast", "conv.ptr"]
mode = "run"
result = 42
*/
enum class E : unsigned long long { a = 0 };
int f() { return 1; }
int *p = nullptr;
void *g = nullptr;
int n[2];
using Word = unsigned long long;
using Signed = long long;
int main() {
  auto v = (decltype(nullptr))0;
  return 42;
}
