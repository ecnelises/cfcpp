/* cf-test
purpose = "A protected member function remains callable after adjusting the derived receiver."
clauses = ["class.protected"]
mode = "run"
result = 42
*/
struct B {
protected:
  int f() { return 42; }
};
struct D : B {
  int get(D &d) { return d.f(); }
};
int main() {
  D d;
  return d.get(d);
}
