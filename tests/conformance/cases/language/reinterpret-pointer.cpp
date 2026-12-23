/* cf-test
purpose = "Preserve the object address when a base has a nonzero displacement."
clauses = ["expr.reinterpret.cast"]
mode = "run"
result = 42
*/
struct Head {
  int a;
};
struct Body {
  int b;
};
struct Message : Head, Body {};
int main() {
  Message m{{1}, {42}};
  Body *view = reinterpret_cast<Body *>(&m);
  void *origin = &m;
  if (static_cast<void *>(view) != origin)
    return 1;
  Message *copy = reinterpret_cast<Message *>(view);
  return copy->b;
}
