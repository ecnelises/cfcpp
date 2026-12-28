/* cf-test
purpose = "Keep the receiver adjustment and function qualifiers when dropping noexcept from a member pointer."
clauses = ["except.handle", "conv.fctptr", "conv.mem"]
mode = "run"
result = 42
*/
struct Left {
  int pad = 1;
};
struct B {
  int n = 42;
  int read() const & noexcept { return n; }
};
struct D : Left, B {};
using P = int (D::*)() const & noexcept;
using Q = int (D::*)() const &;
int main() {
  D d;
  P f = &B::read;
  try {
    throw f;
  } catch (int (D::*)() const &&) {
    return 1;
  } catch (Q q) {
    return (d.*q)();
  } catch (...) {
    return 2;
  }
  return 3;
}
