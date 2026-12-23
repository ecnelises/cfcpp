/* cf-test
purpose = "A primary definition can inherit a default from its forward declaration."
clauses = ["temp.param", "temp.expl.spec"]
mode = "run"
result = 42
*/
template <class T, class U = T> struct Key;
template <class A, class B> struct Key {
  int n = 0;
};
template <> struct Key<int> {
  int n = 42;
};
int main() { return Key<int, int>{}.n; }
