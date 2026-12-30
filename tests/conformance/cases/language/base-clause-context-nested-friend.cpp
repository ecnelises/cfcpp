/* cf-test
purpose = "Derive a friend from a private class of the grantor."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X {
  friend struct F;
  struct I {
    int n = 42;
  };
};
struct F : X::I {};
int main() { return F{}.n; }
