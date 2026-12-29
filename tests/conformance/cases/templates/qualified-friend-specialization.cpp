/* cf-test
purpose = "Retain an ordinary friend that grants access to one specialization."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> struct Reader {
  int get(T &x) { return x.v; }
};

template<class T> class Box {
  int v = 42;
  friend class ::Reader<Box>;
};
int main() {
  Box<int> x;
  return Reader<Box<int>>{}.get(x);
}
