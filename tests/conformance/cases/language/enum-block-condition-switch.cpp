/* cf-test
purpose = "Convert the condition object after referring to an existing class."
clauses = ["stmt.pre", "stmt.switch"]
mode = "run"
result = 42
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  switch (struct V k = {}) {
  default:
    return 42;
  }
}
