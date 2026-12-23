/* cf-test
purpose = "Deleting through a common virtual base destroys the entire hierarchy once."
clauses = ["class.mi","expr.delete","class.dtor"]
mode = "run"
result = 42
hosted = true
*/
int n = 0;
struct V {
  virtual ~V() { n += 2; }
};
struct L : virtual V {
  ~L() { n += 8; }
};
struct R : virtual V {
  ~R() { n += 12; }
};
struct D : L, R {
  ~D() { n += 20; }
};
int main() {
  V *v = new D;
  delete v;
  return n;
}
