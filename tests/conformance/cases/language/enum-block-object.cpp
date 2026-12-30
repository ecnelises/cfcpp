/* cf-test
purpose = "Declare an object together with the unnamed enum."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  enum : unsigned { A = 42 } n = A;
  return n;
}
