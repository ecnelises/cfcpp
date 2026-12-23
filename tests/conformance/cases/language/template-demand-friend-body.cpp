/* cf-test
purpose = "Avoid instantiating an unused elaborated friend specialization."
clauses = ["temp.inst","class.friend"]
mode = "run"
result = 42
*/
template <class T> struct B {
  static_assert(sizeof(T) == 1);
};
template <class T> class A {
  friend struct B<T>;
};
int main() {
  A<int> a;
  return 42;
}
