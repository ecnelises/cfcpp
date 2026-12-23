/* cf-test
purpose = "Return a writable subobject reference from a subscript"
clauses = ["dcl.fct","over.sub"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int &operator[](this S &s, int i) { return s.x; }
};
int main() {
  S s{0};
  s[1] = 42;
  return s.x;
}
