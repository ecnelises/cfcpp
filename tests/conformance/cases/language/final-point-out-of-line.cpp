/* cf-test
purpose = "Bind a late member definition through a nested template call."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> struct Info {
  static int f(T t);
};
template<class T> int leaf(T t) { return Info<T>::f(t); }
template<class T> struct Holder {
  template<class U> int read(U t) { return leaf(t); }
};
int use() { return Holder<int>{}.read(S{}); }
template<class T> int Info<T>::f(T t) { return t.value; }
int main() { return use(); }
