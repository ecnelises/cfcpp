/* cf-test
purpose = "Use a non-member compound assignment for a scoped enumeration."
clauses = ["over.match.oper","over.binary"]
mode = "run"
result = 42
*/
enum class Flag { a = 2, b = 40 };
Flag &operator|=(Flag &x, Flag y) {
  x = Flag(int(x) | int(y));
  return x;
}
int main() {
  Flag x = Flag::a;
  x |= Flag::b;
  return int(x);
}
