/* cf-test
purpose = "Preserve the value category of a valid reference cast."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  return (int &)x;
}
