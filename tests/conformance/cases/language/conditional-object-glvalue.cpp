/* cf-test
purpose = "A same-category conditional glvalue retains the selected identity without a copy."
clauses = ["expr.cond", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Object {
  int n;
  Object(int x) : n(x) {}
  Object(const Object &) = delete;
  Object(Object &&) = delete;
};
int main() {
  Object x(1), y(2);
  (true ? x : y).n = 42;
  Object &&z = false ? static_cast<Object &&>(y) : static_cast<Object &&>(x);
  return &z == &x ? z.n : 1;
}
