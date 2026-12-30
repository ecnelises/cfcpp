/* cf-test
purpose = "Find the enclosing class friend from a delayed dependent call."
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
template<class T> int read(T *p) { return leaf(p); }
struct Container {
  using Key = Container;
  inline static int n = read((Key *)0);
  friend int leaf(Key *) { return 42; }
};
int main() { return Container::n; }
