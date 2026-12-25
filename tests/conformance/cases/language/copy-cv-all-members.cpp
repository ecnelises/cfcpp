/* cf-test
purpose = "A non-const copy parameter required by any element changes selection for every direct member."
clauses = ["class.copy.ctor"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  constexpr Value() : n(0) {}
  constexpr Value(Value&) : n(17) {}
  constexpr Value(const Value&) noexcept : n(25) {}
};
struct Only { Only() = default; Only(Only&) {} };
struct Nested { Only row[2]; };
struct Row { Value cell; Nested child; const Value fixed; };
int main() {
  Row a{};
  Row b = a;
  return b.cell.n + b.fixed.n;
}
