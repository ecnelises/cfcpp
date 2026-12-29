/* cf-test
purpose = "A class prvalue does not provide the required glvalue for reinterpretation."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.type.reference"
*/
struct X {
  int x;
};
int main() {
  int &x = (int &)X{42}; // cf-fail
  return x;
}
