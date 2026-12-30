/* cf-test
purpose = "Keep independent underlying types in nested block scopes."
clauses = ["dcl.enum", "basic.scope.block"]
mode = "run"
result = 42
*/
enum E { v = 1 };
int main() {
  enum E : int;
  {
    enum E : short;
    enum E : short { w = 42 };
    return w;
  }
}
