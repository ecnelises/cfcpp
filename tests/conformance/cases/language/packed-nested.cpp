/* cf-test
purpose = "An embedded unpacked object and its array elements keep their internal offsets."
clauses = ["class.mem", "expr.sub", "cpp.pragma"]
mode = "run"
result = 42
*/
struct Value { int n; long long x; };
#pragma pack(push, 1)
struct Row { char c; Value data[2]; };
#pragma pack(pop)
static_assert(sizeof(Row) == 33);
constexpr int read() {
  Row row{3, {{1, 20}, {2, 19}}};
  Value &v = row.data[1];
  ++v.x;
  return int(row.data[0].x + v.n + v.x);
}
static_assert(read() == 42);
int main() { return read(); }
