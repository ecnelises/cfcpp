/* cf-test
purpose = "Copy assignment qualifies array elements using the containing object's declared parameter."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct Value {
  int n = 0;
  constexpr Value& operator=(Value&) { n = 17; return *this; }
  constexpr Value& operator=(const Value&) noexcept { n = 25; return *this; }
};
struct Row { Value cell[3]; mutable Value tail[2]; };
int main() {
  Row a, b;
  b = a;
  return b.cell[2].n + b.tail[1].n;
}
