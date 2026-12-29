/* cf-test
purpose = "Use an exact pointer target to remove an unrelated C++ overload."
clauses = ["over.over"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value(int);
int inspect_value(double) { return 0; }
} // namespace a
namespace b {
extern "C" int inspect_value(int n) { return n; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() {
  int (*f)(int) = &inspect_value;
  return f(42);
}
