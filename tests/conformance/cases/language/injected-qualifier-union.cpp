/* cf-test
purpose = "Find a union's static member through the injected union name."
clauses = ["class.qual"]
mode = "run"
result = 42
*/
union U {
  int i;
  static constexpr int k = 42;
};
int main() { return U::U::k; }
