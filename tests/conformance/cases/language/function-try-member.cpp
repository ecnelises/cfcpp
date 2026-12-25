/* cf-test
purpose = "Retain handlers when parsing a deferred member body and rethrow into an enclosing handler"
clauses = ["except.handle", "except.throw"]
mode = "run"
result = 42
*/
class Fail {
public:
  void run(int n) const try { throw n; }
  catch (int value) { if (value == n) throw; }
};
int main() {
  try { Fail{}.run(42); }
  catch (int n) { return n; }
  return 0;
}
