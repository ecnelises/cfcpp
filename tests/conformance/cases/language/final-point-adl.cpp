/* cf-test
purpose = "Find a hidden friend of a nested class completed within the same class definition."
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
template<class T> int read(T *p) { return leaf(p); }
struct Container {
  struct Key;
  inline static int n = read((Key *)0);
  struct Key {
    friend int leaf(Key *) { return 42; }
  };
};
int main() { return Container::n; }
