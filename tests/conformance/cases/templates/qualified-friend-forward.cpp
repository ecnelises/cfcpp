/* cf-test
purpose = "A later definition preserves the primary template granted access by a forward declaration."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> class R;
template<class T> class Box {
  template<typename U> friend class ::R;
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
