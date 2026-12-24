/* cf-test
purpose = "A spliced namespace alias can qualify a name"
clauses = ["expr.reflect", "basic.splice"]
mode = "run"
result = 42
years = [26]
*/
namespace A {
constexpr int v = 42;
}
namespace B = A;
static_assert(^^A != ^^B);
int main() { return [:^^B:] ::v; }
