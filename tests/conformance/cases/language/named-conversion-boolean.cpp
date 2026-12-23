/* cf-test
purpose = "Invoke an explicit boolean conversion on a prvalue."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  explicit operator bool() const { return true; }
};
int main() { return X{}.operator bool() ? 42 : 1; }
