/* cf-test
purpose = "A qualified base call suppresses polymorphic dispatch after adjustment."
clauses = ["class.mi","class.virtual"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
  virtual int get() { return n; }
};
struct A : virtual V {
  int get() override { return V::get() + 41; }
};
struct D : A {
  int padding;
};
int main() {
  D d;
  return d.get();
}
