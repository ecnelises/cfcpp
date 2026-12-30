/* cf-test
purpose = "Track jump targets in the body of a destructor."
clauses = ["stmt.dcl", "class.dtor"]
mode = "run"
result = 42
*/
int trace;
void write(int &v) { v = 42; }
struct S {
  ~S() {
    goto T;
    int x;
  T:
    write(x);
    trace = x;
  }
};
int main() {
  {
    S s;
  }
  return trace;
}
