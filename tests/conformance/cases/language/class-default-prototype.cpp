/* cf-test
purpose = "Retain the default when an out-of-class definition changes the parameter name."
clauses = ["class.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Reader {
  int read(int value = sizeof(Reader)) const;
  char a[42];
};
int Reader::read(int n) const { return n; }
int main() {
  Reader r;
  return r.read();
}
