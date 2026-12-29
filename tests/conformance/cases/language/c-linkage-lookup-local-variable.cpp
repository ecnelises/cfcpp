/* cf-test
purpose = "Import matching declarations into a block."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int value;
}
namespace b {
extern "C" {
int value = 42;
}
} // namespace b
int main() {
  using a::value;
  using b::value;
  return value;
}
