/* cf-test
purpose = "A static member specialization forms an ordinary function pointer."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> static T get(T v) { return 40 + v; }
};
int main() { int (*p)(int) = &Box::get; return p(2); }
