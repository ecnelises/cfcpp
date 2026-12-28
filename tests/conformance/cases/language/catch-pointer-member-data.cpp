/* cf-test
purpose = "A pointer to data member can gain qualification while a pointer-to-member base conversion is excluded."
clauses = ["except.handle", "conv.qual", "conv.mem"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
};
struct D : B {};
int main() {
  D d;
  try {
    throw &B::n;
  } catch (int D::*) {
    return 1;
  } catch (const int B::*p) {
    return d.*p;
  } catch (...) {
    return 2;
  }
  return 3;
}
