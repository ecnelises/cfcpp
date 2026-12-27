/* cf-test
purpose = "Finishing a nested handler restores the constructor handler's exception before the implicit rethrow."
clauses = ["except.handle", "except.throw", "except.pre"]
mode = "run"
result = 42
*/
int seen;
struct Obj {
  Obj() try { throw 40; }
  catch (int n) {
    try {
      throw 2;
    } catch (int m) {
      seen = m;
    }
  }
};
int main() {
  try {
    Obj obj;
  } catch (int n) {
    return n + seen;
  }
  return 1;
}
