/* cf-test
purpose = "Instantiate a nested default only when the caller omits its argument."
clauses = ["class.mem", "temp.inst", "dcl.fct.default"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  static int read(int x = sizeof(Box) + T::value) { return x; }
  int payload;
};
struct Tag {
  static constexpr int value = 38;
};
int main() { return Box<Tag>::read() + Box<int>::read(0); }
