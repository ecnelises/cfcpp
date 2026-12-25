/* cf-test
purpose = "Passing a class object by value evaluates the copy constructor defaults exactly once."
clauses = ["class.copy.ctor", "expr.call"]
mode = "run"
result = 42
*/
int calls;
struct X {
  int value;
  X() : value(0) {}
  X(const X&, int n = ++calls) : value(40 + n) {}
};
int read(X x) { return x.value; }
int main() {
  X x;
  int result = read(x);
  return result + calls;
}
