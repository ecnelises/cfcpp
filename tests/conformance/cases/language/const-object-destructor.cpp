/* cf-test
purpose = "Permit a const complete object to change its state in its destructor body."
clauses = ["class.dtor","dcl.type.cv"]
mode = "run"
result = 42
*/
int m;
struct X {
  int n;
  ~X() {
    ++n;
    m = n;
  }
};
int main() {
  {
    const X x{41};
  }
  return m;
}
