/* cf-test
purpose = "A null pointer can only match the same public unambiguous bases as a non-null pointer of its type."
clauses = ["except.handle", "conv.ptr", "class.mi"]
mode = "run"
result = 42
*/
struct O {
  int x = 42;
};
struct A : virtual O {};
struct B : A {};
struct X : O {};
int main() {
  A *v = nullptr;
  try {
    throw v;
  } catch (X *) {
    return 1;
  } catch (B *) {
    return 2;
  } catch (const O *p) {
    return p ? 3 : 42;
  } catch (...) {
    return 4;
  }
}
