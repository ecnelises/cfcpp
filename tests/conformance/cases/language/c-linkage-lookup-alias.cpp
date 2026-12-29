/* cf-test
purpose = "Compare the underlying function parameter types through an alias."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
struct Type {
  int n;
};
extern "C" int inspect_value(const Type &);
} // namespace a
namespace b {
using Other = a::Type;
extern "C" int inspect_value(const Other &x) { return x.n; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() { return inspect_value(a::Type{42}); }
