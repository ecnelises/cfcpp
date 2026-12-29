/* cf-test
purpose = "Declare two pure virtual members in one declaration."
clauses = ["dcl.decl"]
mode = "run"
result = 42
*/
struct T {
  virtual int f() = 0, g() = 0;
};
int main() { return 42; }
