/* cf-test
purpose = "A handler's by-value declaration requires a usable copy constructor even if no matching exception is thrown."
clauses = ["except.handle", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() = default;
  X(const X&, int = 2) = delete;
};
int main() {
  try {
    throw 1;
  } catch (X x) { // cf-fail
    return 1;
  }
}
