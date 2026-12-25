/* cf-test
purpose = "Check access to a handler parameter's copy constructor even if the handler is never reached."
clauses = ["except.handle", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  X(const X&, int = 2) {}
public:
  X() = default;
};
int main() {
  try {
    throw 1;
  } catch (X x) { // cf-fail
    return 1;
  }
}
