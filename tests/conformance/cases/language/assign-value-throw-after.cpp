/* cf-test
purpose = "The assignment parameter is destroyed if the member operator throws before returning."
clauses = ["class.copy.assign", "except.ctor"]
mode = "run"
result = 42
*/
int destroyed;
struct X {
  int copy;
  X() : copy(0) {}
  X(const X&) : copy(1) {}
  ~X() { destroyed += copy; }
  void operator=(X) { throw 41; }
};
struct Row { X x; };
int main() {
  Row a{}, b{};
  try { a = b; }
  catch (int value) { return value + destroyed; }
  return 0;
}
