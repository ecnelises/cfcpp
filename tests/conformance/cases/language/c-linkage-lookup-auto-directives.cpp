/* cf-test
purpose = "Deduce the function pointer through two using-directives."
clauses = ["over.over"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int probe(int);
}
namespace b {
extern "C" int probe(int n) { return n; }
} // namespace b
using namespace a;
using namespace b;
int main() {
  auto fp = &probe;
  return fp(42);
}
