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
const int *other() { return &lookup(false); }
