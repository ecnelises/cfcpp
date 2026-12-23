/* cf-test
purpose = "Member lookup preserves a dominating override in the other branch."
clauses = ["class.mi","class.member.lookup"]
mode = "run"
result = 42
*/
struct V {
  virtual int f() { return 1; }
};
struct L : virtual V {};
struct R : virtual V {
  int f() override { return 42; }
};
struct D : L, R {};
int main() {
  D d;
  return d.f();
}
