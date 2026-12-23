/* cf-test
purpose = "Keep a friend specialization free to derive from its grantor."
clauses = ["temp.inst","class.friend"]
mode = "run"
result = 42
*/
template <class T> struct B;
template <class T> class A {
  friend class B<T>;
  int value = 42;
};
template <class T> struct B : A<T> {
  int read() { return this->value; }
};
int main() {
  A<int> a;
  B<int> b;
  return b.read();
}
