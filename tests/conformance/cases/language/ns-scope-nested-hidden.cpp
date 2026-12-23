/* cf-test
purpose = "A local type alias takes precedence over a namespace made visible by a directive."
clauses = ["namespace.udir", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace pkg::Name {
inline constexpr int value = 99;
}
struct Type {
  static constexpr int value = 42;
};
using namespace pkg;
int main() {
  using Name = Type;
  return Name::value;
}
