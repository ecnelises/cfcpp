/* cf-test
purpose = "Passing an embedded base by value slices into an independent object."
clauses = ["class.mi","class.copy.ctor"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
};
struct B : virtual V {};
struct D : B {
  int k;
};
int get(B b) {
  b.n++;
  return b.n;
}
int main() {
  D d;
  d.n = 41;
  int k = get(d);
  return d.n == 41 ? k : 0;
}
