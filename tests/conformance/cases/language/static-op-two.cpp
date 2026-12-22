/* cf-test
purpose = "Overloaded multidimensional subscripting takes one parameter per index"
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
  int operator[](int i, int j) const { return 10 * i + j; } // cf-fail
};
int main() { return X{}[4, 2]; }
