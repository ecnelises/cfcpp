/* cf-test
purpose = "Find and adjust an injected member through a derived class."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
struct B {
  union {
    int i;
    double d;
  };
};
struct D : B {
  int j;
};
int main() {
  D d;
  d.i = 40;
  d.j = 2;
  return d.i + d.j;
}
