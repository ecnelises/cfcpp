/* cf-test
purpose = "Check viability with a default inside a noexcept expression."
clauses = ["dcl.fct.default"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value(long, int = 7);
}
namespace b {
extern "C" int inspect_value(long x, int y) { return x + y; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() {
  if (noexcept(inspect_value(35L)))
    return 1;
  return inspect_value(35L);
}
