/* cf-test
purpose = "Use an out-of-line member definition through a dependent call in a fold."
clauses = ["temp.point", "temp.variadic"]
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
template<class... T> int read(T... t) { return (leaf(t) + ...); }
int use() { return read(S{}, S{}) / 2; }
template<class T> int Info<T>::f(T t) { return t.value; }
int main() { return use(); }
