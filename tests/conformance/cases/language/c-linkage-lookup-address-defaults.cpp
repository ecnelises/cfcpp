/* cf-test
purpose = "Ignore defaults from both scopes when selecting a function address."
clauses = ["over.over"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value(long, int = 7);
}
namespace b {
extern "C" int inspect_value(long x, int y = 12) { return x + y; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() {
  using F = int (*)(long, int);
  F f = &inspect_value;
  return f(40L, 2);
}
