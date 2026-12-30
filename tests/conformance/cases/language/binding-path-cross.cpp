/* cf-test
purpose = "Share the same static guard, chosen owner and member address between two translation units."
clauses = ["basic.def.odr", "class.temporary", "stmt.dcl"]
mode = "run"
result = 42
units = ["units/binding-path-cross.cc"]
*/
inline int made;
struct Holder {
  int a, b;
  Holder(int n) : a(n), b(n + 1) { ++made; }
  ~Holder() { --made; }
};
inline const int &lookup(bool flag) {
  static const int &v = flag ? Holder(42).a : Holder(0).b;
  return v;
}
const int *other();
int main() {
  auto p = &lookup(true);
  if (p != other() || made != 1)
    return 1;
  return *p;
}
