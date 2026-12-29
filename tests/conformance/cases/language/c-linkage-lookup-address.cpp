/* cf-test
purpose = "Select an explicitly typed function pointer from imported declarations."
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
using a::probe;
using b::probe;
int main() {
  int (*fp)(int) = &probe;
  return fp(42);
}
