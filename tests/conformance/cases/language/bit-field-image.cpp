/* cf-test
purpose = "A returned constexpr object materializes all fields and omits storage padding."
clauses = ["class.bit","expr.const"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 7;
  unsigned y : 6;
};
constexpr S get() {
  S s{};
  s.x = 44;
  s.y = 2;
  return s;
}
constexpr S s = get();
static_assert(s.x - s.y == 42);
int main() { return s.x - s.y; }
