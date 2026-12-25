/* cf-test
purpose = "Rewritten comparison candidates compete with built-in comparison operators using standard conversion ranks."
clauses = ["over.match.oper", "over.built"]
mode = "run"
result = 42
*/
struct Num {
  int value;
  operator int() const { return value; }
  bool operator==(int x) const { return value == x && x == 5; }
};
struct OnlyConv {
  int value;
  operator int() const { return value; }
};
bool operator==(const OnlyConv &, const char *) { return false; }
int main() {
  Num n{5};
  OnlyConv c{42};
  return (5 == n && c == 42) ? 42 : 1;
}
