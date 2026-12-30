/* cf-test
purpose = "Use an anonymous enumerator as a switch case constant."
clauses = ["stmt.label", "stmt.switch"]
mode = "run"
result = 42
*/
int main() {
  enum : short { answer = 42 };
  switch (42) {
  case answer:
    return answer;
  [[unlikely]] default:
    return 0;
  }
}
