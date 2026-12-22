/* cf-test
purpose = "Access to a virtual function is checked against the static type even when the final overrider is private."
clauses = ["class.access.virt"]
mode = "run"
result = 42
*/
struct B {
  virtual int get() = 0;
};
class X : public B {
  int get() override { return 42; }
};
int main() {
  X x;
  B &b = x;
  return b.get();
}
