/* cf-test
purpose = "Compare every subobject in a defaulted equality operator."
clauses = ["basic.scope.scope", "class.eq"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int _, _;
  bool operator==(X const &) const = default;
};
int main() {
  X x{6, 7}, y{6, 8};
  return x == y ? 1 : 42;
}
