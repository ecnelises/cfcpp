/* cf-test
purpose = "Use a class field that hides a namespace type."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct X {};
struct C {
  int X = 42;
  int f() { return X; }
};
int main() { return C{}.f(); }
