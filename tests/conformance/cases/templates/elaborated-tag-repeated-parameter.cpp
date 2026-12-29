/* cf-test
purpose = "Two function declarations can introduce and reuse one tag."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
void f(struct S *);
void g(struct S *);
struct S {
  int n;
};
int main() { return S{42}.n; }
