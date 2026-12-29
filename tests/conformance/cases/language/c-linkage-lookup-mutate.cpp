/* cf-test
purpose = "Mutate the imported object and read through the declaring namespace."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value;
}
namespace b {
extern "C" {
int inspect_value = 40;
}
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() {
  inspect_value += 2;
  return a::inspect_value;
}
