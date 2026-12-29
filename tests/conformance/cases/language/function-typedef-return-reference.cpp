/* cf-test
purpose = "Modify the referent through an indirect call returning a reference."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int &F(int &);
int &id(int &n) { return n; }
int main() {
  F *p = id;
  int n = 41;
  ++p(n);
  return n;
}
