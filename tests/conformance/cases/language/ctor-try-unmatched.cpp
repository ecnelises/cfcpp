/* cf-test
purpose = "An unmatched constructor catch propagates the exception without repeating member destruction."
clauses = ["except.ctor", "except.handle", "except.pre"]
mode = "run"
result = 42
*/
int count;
struct Part { ~Part() { ++count; } };
struct Value {
  Part p;
  Value() try { throw 42; }
  catch (long) { count += 10; }
};
int main() {
  try {
    Value v;
  } catch (int x) {
    return count == 1 ? x : 1;
  }
  return 2;
}
