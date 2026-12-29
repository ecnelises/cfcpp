/* cf-test
purpose = "A globally qualified friend names the primary and can access private data."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> struct Reader {
  int get(T &x) { return x.v; }
};

template<class T> class Box {
  int v = 42;
  template<class U> friend class ::Reader;
};
int main() {
  Box<int> x;
  return Reader<Box<int>>{}.get(x);
}
