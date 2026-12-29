/* cf-test
purpose = "A new unqualified primary declared by a friend can later be defined in the same namespace."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> class Box {
  template<class> friend class R;
  int v = 42;
};
template<class T> class R {
public:
  int get(T &x) { return x.v; }
};
int main() {
  Box<int> b;
  return R<Box<int>>{}.get(b);
}
