/* cf-test
purpose = "Dispatch to the derived override through the common virtual base."
clauses = ["class.mi","class.virtual"]
mode = "run"
result = 42
*/
struct V {
  virtual int get() { return 1; }
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {
  int get() override { return 42; }
};
int main() {
  D d;
  V &v = d;
  return v.get();
}
