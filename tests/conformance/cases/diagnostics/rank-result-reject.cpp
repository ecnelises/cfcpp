/* cf-test
purpose = "Do not materialize a copy of the same reference-related type"
clauses = ["dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
struct L {
  int n;
  operator int &() { return n; }
};
int main() {
  L l{};
  int &&r = l; // cf-fail
  return r;
}
