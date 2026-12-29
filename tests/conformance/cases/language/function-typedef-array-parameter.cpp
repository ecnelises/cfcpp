/* cf-test
purpose = "Verify array parameter adjustment in a typedef."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int p[3]);
int g(int *p) { return p[0] + p[2]; }
int main() {
  int n[] = {19, 0, 23};
  F *p = g;
  return p(n);
}
