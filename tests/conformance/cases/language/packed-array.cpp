/* cf-test
purpose = "A pointer produced by array decay carries the alignment of the packed array."
clauses = ["conv.array", "expr.sub", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct Array { char tag; int data[5]; };
#pragma pack(pop)
constexpr int f() {
  Array a{};
  auto p = a.data;
  p[3] = 42;
  return a.data[3];
}
static_assert(f() == 42);
int main() { return f(); }
