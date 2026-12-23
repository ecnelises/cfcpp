/* cf-test
purpose = "Destroy earlier subobjects if construction of a later member throws."
clauses = ["class.inhctor.init", "except.ctor"]
mode = "run"
result = 42
*/
int order = 0;
struct Base {
  Base(int x) { order = x; }
  ~Base() { order = order * 10 + 2; }
};
struct Fails {
  Fails() { throw 7; }
};
struct D : Base {
  using Base::Base;
  Fails f;
  ~D() { order = 0; }
};
int main() {
  try {
    D d(4);
  } catch (int x) {
    if (x == 7)
      return order;
  }
  return 1;
}
