/* cf-test
purpose = "Preserve named fixed-base enum declarations."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  enum Code : unsigned { answer = 42 };
  return answer;
}
