/* cf-test
purpose = "Pass a context pointer through a void callback."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef void Idle(void *user, int n);
void set(void *p, int v) { *static_cast<int *>(p) = v; }
void invoke(Idle cb, void *p) { cb(p, 42); }
int main() {
  int n = 0;
  invoke(set, &n);
  return n;
}
