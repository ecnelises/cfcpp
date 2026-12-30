/* cf-test
purpose = "Use an elaborated enumeration type in the condition of an ordinary for loop."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  for (; enum Key k = Good;)
    return 42;
  return 42;
}
