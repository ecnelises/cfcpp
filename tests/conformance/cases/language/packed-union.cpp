/* cf-test
purpose = "Unaligned anonymous union members retain the active member through assignment."
clauses = ["class.union", "class.union.anon", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct Value {
  char kind;
  union { int n; long long x; };
};
#pragma pack(pop)
static_assert(sizeof(Value) == 9);
int main() {
  Value v{};
  v.n = 10;
  v.x = v.n + 32;
  long long Value::*p = &Value::x;
  return int(v.*p);
}
