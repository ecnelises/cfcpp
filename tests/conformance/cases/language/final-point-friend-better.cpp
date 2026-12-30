/* cf-test
purpose = "Include an associated friend declared after the static initializer."
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
int leaf(...) { return 0; }
template<class T> int read(T *p) { return leaf(p); }
struct Container {
  using Key = Container;
  inline static int n = read((Key *)0);
  friend int leaf(Key *) { return 42; }
};
int main() { return Container::n; }
