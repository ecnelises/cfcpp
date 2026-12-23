/* cf-test
purpose = "Adjust a derived object to the reference of the second base"
clauses = ["dcl.fct","class.derived"]
mode = "run"
result = 42
years = [23,26]
*/
struct B {
  int x;
  int read(this B &s) { return s.x; }
};
struct A {
  int x;
};
struct S : A, B {};
int main() {
  S s{{1}, {42}};
  return s.read();
}
