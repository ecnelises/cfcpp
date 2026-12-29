/* cf-test
purpose = "Do not remove defaulted parameters from the function type."
clauses = ["over.over"]
mode = "diagnose"
code = "E.type.conversion"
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
  int (*f)(long) = &inspect_value; // cf-fail
  return f(42);
}
