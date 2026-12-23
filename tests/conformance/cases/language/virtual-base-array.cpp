/* cf-test
purpose = "Each element of an array has independent virtual base storage."
clauses = ["class.mi","dcl.array"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
};
struct B : virtual V {};
struct D : B {
  int pad[3];
};
int main() {
  D d[2];
  d[1].n = 41;
  B &b = d[1];
  return b.n + d[0].n;
}
