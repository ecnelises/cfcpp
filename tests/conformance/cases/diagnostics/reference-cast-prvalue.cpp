/* cf-test
purpose = "Do not reinterpret an integer prvalue as a mutable lvalue."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  int &x = (int &)42; // cf-fail
  return x;
}
