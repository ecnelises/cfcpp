/* cf-test
purpose = "Successive base constructor bodies observe earlier mutations."
clauses = ["class.mi","class.cdtor"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
};
struct L : virtual V {
  L() { n *= 2; }
};
struct R : virtual V {
  R() { n += 40; }
};
struct D : L, R {};
int main() {
  D d;
  return d.n;
}
