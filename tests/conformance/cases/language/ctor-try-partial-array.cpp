/* cf-test
purpose = "A constructor handler observes destruction of only the completed array elements."
clauses = ["except.pre", "except.ctor", "except.handle"]
mode = "run"
result = 42
*/
int trace, created;
struct Part {
  int id;
  Part() : id(++created) {
    if (id == 3)
      throw 42;
  }
  ~Part() { trace = 10 * trace + id; }
};
struct Value {
  Part items[4];
  Value() try {} catch (...) { trace += 100; }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return trace == 121 && created == 3 ? n : 1;
  }
  return 2;
}
