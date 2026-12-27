/* cf-test
purpose = "An immediate invocation returns the address of a packed member."
clauses = ["expr.const", "dcl.constexpr", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct Record { char tag; int n; };
#pragma pack(pop)
constexpr Record record{1, 42};
consteval const int *address() { return &record.n; }
static_assert(*address() == 42);
int main() { return *address(); }
