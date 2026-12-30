/* cf-test
purpose = "Defer a static member array definition."
clauses = ["dcl.array", "class.static.data"]
mode = "run"
result = 42
*/
struct S;
struct C {
  static S a[2];
};
int main() { return 42; }
