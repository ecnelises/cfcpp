/* cf-test
purpose = "The derived to base pointer conversion never applies through an extra indirection."
clauses = ["except.handle", "conv.ptr", "conv.qual"]
mode = "run"
result = 42
*/
struct A {};
struct B {
  int n = 42;
};
struct C : B {};
int main() {
  C a;
  C *p = &a;
  try {
    throw &p;
  } catch (B **) {
    return 1;
  } catch (const B *const *) {
    return 2;
  } catch (void *) {
    return 42;
  }
  return 3;
}
