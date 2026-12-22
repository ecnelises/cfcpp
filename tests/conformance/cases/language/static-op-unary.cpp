/* cf-test
purpose = "The unparenthesized comma in a subscript separates arguments beginning in C++23"
clauses = ["expr.sub","over.sub"]
mode = "diagnose"
[cxx20]
mode = "run"
result = 42
[cxx23]
code = "E.overload.none"
[cxx26]
code = "E.overload.none"
*/
struct X {
  int operator[](int i) const { return i; }
};
int main() {
  return X{}[0, 42]; // cf-fail
}
