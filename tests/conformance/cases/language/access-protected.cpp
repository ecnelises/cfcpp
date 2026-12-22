/* cf-test
purpose = "A derived member uses a protected data member through an object of its own class."
clauses = ["class.protected"]
mode = "run"
result = 42
*/
struct B {
protected:
  int n = 42;
};
struct D : B {
  int get(D &d) { return d.n; }
};
int main() {
  D d;
  return d.get(d);
}
