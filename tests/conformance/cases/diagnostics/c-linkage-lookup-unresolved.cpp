/* cf-test
purpose = "Keep target-free deduction ambiguous in the presence of a distinct overload."
clauses = ["over.over"]
mode = "diagnose"
code = "E.sema"
*/
namespace a {
extern "C" int inspect_value(int);
int inspect_value(double) { return 1; }
} // namespace a
namespace b {
extern "C" int inspect_value(int n) { return n; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() {
  auto f = &inspect_value; // cf-fail
  return f(42);
}
