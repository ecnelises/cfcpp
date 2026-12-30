/* cf-test
purpose = "End loop initializer lifetimes in reverse declaration order."
clauses = ["stmt.jump", "stmt.for"]
mode = "run"
result = 42
*/
int trace;
struct D {
  int n;
  D(int i) : n(i) {}
  ~D() { trace = trace * 10 + n; }
};
int main() {
  for (D a(2), b(4); true;)
    goto lab;
lab:
  return trace;
}
