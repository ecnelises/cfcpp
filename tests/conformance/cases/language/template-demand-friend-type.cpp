/* cf-test
purpose = "Name a friend specialization without the elaborated type keyword."
clauses = ["temp.inst","class.friend"]
mode = "run"
result = 42
*/
template <class T> struct B {
  static_assert(sizeof(T) == 1);
};
template <class T> class A {
  friend B<T>;
};
int main() {
  A<int> a;
  return 42;
}
