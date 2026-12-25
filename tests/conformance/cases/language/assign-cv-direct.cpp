/* cf-test
purpose = "A non-const assignment required by another member affects implicit assignment through bases."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct Value {
  int n = 0;
  constexpr Value& operator=(Value&) { n = 17; return *this; }
  constexpr Value& operator=(const Value&) noexcept { n = 25; return *this; }
};
struct Only { Only& operator=(Only&) { return *this; } };
struct Row : Value { Only child; Value extra; };
int main() {
  Row a, b;
  b = a;
  return b.n + b.extra.n + 8;
}
