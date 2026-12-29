/* cf-test
purpose = "Match an adjusted array parameter against the pointer definition."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value(int[]);
}
namespace b {
extern "C" int inspect_value(int *n) { return *n; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() {
  int n[1] = {42};
  return inspect_value(n);
}
