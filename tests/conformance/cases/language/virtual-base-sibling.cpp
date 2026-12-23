/* cf-test
purpose = "An override on one branch also governs calls through the other."
clauses = ["class.mi","class.virtual"]
mode = "run"
result = 42
*/
struct V {
  virtual int get() { return 1; }
};
struct L : virtual V {
  int n = 42;
  int get() override { return n; }
};
struct R : virtual V {};
struct D : L, R {};
int main() {
  D d;
  R &r = d;
  return r.get();
}
