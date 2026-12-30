/* cf-test
purpose = "Keep the ordinary fallback if no associated overload is supplied."
clauses = ["temp.point", "basic.lookup.argdep"]
mode = "run"
result = 0
*/
int leaf(...) { return 0; }
template<class T> int read(T *p) { return leaf(p); }
struct Container {
  struct Key;
  inline static int n = read((Key *)0);
};
int main() { return Container::n; }
