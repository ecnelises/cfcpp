/* cf-test
purpose = "Find a type alias declared after the function in the same class."
clauses = ["class.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
using Word = char;
struct Header {
  static int read(int n = sizeof(Word)) { return n; }
  using Word = long long;
};
int main() { return 34 + Header::read(); }
