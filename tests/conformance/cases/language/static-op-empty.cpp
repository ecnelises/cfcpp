/* cf-test
purpose = "An overloaded subscript can accept an empty argument list"
clauses = ["over.sub","expr.sub"]
mode = "diagnose"
[cxx20]
code = "E.version"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
struct X {
  int operator[]() const { return 42; } // cf-fail
};
int main() { return X{}[]; }
