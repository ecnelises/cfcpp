/* cf-test
purpose = "Read a definition introduced before another declaration."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" {
int inspect_value = 25;
}
} // namespace a
namespace b {
extern "C" int inspect_value;
}
using a::inspect_value;
using b::inspect_value;

int main() {
  b::inspect_value += 17;
  return inspect_value;
}
