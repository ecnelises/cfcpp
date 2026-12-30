/* cf-test
purpose = "Declare an unscoped anonymous enum with an explicit unsigned base."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  enum : unsigned { answer = 42 };
  return answer;
}
