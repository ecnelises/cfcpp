/* cf-test
purpose = "Track jump targets in the body of a constructor."
clauses = ["stmt.dcl", "class.ctor"]
mode = "run"
result = 42
*/
void write(int &v) { v = 42; }
struct S {
  int n;
  S() {
    goto T;
    int x;
  T:
    write(x);
    n = x;
  }
};
int main() { return S{}.n; }
