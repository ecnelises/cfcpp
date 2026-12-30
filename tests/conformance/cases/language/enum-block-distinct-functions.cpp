/* cf-test
purpose = "Limit label identity to one function."
clauses = ["stmt.label"]
mode = "run"
result = 42
*/
int one() {
here:
  return 40;
}
int two() {
here:
  return 2;
}
int main() { return one() + two(); }
