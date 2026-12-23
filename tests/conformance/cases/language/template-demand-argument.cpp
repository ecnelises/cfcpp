/* cf-test
purpose = "Passing a class as an unused template argument does not instantiate it."
clauses = ["temp.inst","temp.arg.type"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static_assert(sizeof(T) > 8);
};
template <class T> struct Tag {
  int n;
};
int main() {
  Tag<X<int>> a{42};
  return a.n;
}
