/* cf-test
purpose = "A handler can bind an unambiguous public virtual base of the exception object."
clauses = ["class.mi","except.handle"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct B : virtual V {};
struct D : B {
  int k = 2;
};
int main() {
  try {
    throw D{};
  } catch (V &ref) {
    return ref.n;
  }
  return 1;
}
