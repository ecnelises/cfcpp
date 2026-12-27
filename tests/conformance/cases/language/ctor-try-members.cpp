/* cf-test
purpose = "Completed members and the base are destroyed before entry to the constructor handler."
clauses = ["except.ctor", "except.handle", "except.pre", "class.base.init"]
mode = "run"
result = 42
*/
int trace;
struct Part {
  int n;
  ~Part() { trace = trace * 10 + n; }
};
struct Base {
  ~Base() { trace = trace * 10 + 1; }
};
struct Fails {
  Fails() { throw 42; }
  ~Fails() { trace = -1; }
};
struct Value : Base {
  Part a, b;
  Fails last;
  Value() try : a{2}, b{3}, last() {
    trace = -2;
  } catch (int) {
    trace = trace * 10 + 4;
  }
  ~Value() { trace = -3; }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return trace == 3214 ? n : 1;
  }
  return 2;
}
