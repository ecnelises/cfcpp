/* cf-test
purpose = "An elaborated return type in a friend function template still needs arguments."
clauses = ["temp.local", "class.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template.argument"
*/
template<class T> struct Reader {
  int get(T &x) { return x.v; }
};

template<class T> class Box {
  int v = 42;
  template<class U> friend class ::Reader f(U); // cf-fail
};
int main() {
  Box<int> x;
  return Reader<Box<int>>{}.get(x);
}
