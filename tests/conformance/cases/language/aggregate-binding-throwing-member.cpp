/* cf-test
purpose = "Release the owner of a reference element if the next class member fails to construct."
clauses = ["except.ctor", "class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int v;
  D(int x) : v(x) { ++live; }
  ~D() { --live; }
};
struct M {
  int x;
  M() { throw 2; }
};
struct R {
  const D &d;
  M v;
};
int main() {
  try {
    static R a{D(0), M{}};
    return 1;
  } catch (int) {
    return live ? 2 : 42;
  }
}
