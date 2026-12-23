/* cf-test
purpose = "A nested pair of layout-compatible classes extends the common initial sequence."
clauses = ["class.mem","class.union"]
mode = "run"
result = 42
*/
struct Inner {
  int key;
};
struct Header {
  const int id;
};
struct A {
  Inner a;
  int x;
};
struct B {
  Header b;
  int y;
};
union U {
  A a;
  B b;
};
int main() {
  U u{{{2}, 42}};
  return u.b.y;
}
