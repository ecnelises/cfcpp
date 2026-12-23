/* cf-test
purpose = "A derived override discharges the pure virtual requirement on both branches."
clauses = ["class.mi","class.abstract","class.virtual"]
mode = "run"
result = 42
*/
struct V {
  virtual int f() = 0;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {
  int f() override { return 42; }
};
int main() {
  D d;
  V &v = d;
  return v.f();
}
