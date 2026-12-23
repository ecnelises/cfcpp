/* cf-test
purpose = "A by-value derived parameter owns its virtual base links."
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
int get(D d) {
  d.n++;
  return d.n;
}
int main() {
  D d;
  d.n = 41;
  int k = get(d);
  return d.n == 41 ? k : 0;
}
