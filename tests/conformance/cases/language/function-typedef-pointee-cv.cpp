/* cf-test
purpose = "Preserve volatile on the pointee of a parameter."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(volatile int *);
int g(volatile int *p) { return *p; }
int main() {
  volatile int n = 42;
  F *p = g;
  return p(&n);
}
