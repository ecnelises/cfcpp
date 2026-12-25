/* cf-test
purpose = "A default argument qualifying a pointer keeps cv at the pointer layer in deduction"
clauses = ["temp.alias", "temp.deduct.type", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class U = const T> using View = U&;
template<class T> using Address = View<T*>;
template<class T> int read(Address<T> p) { return *p; }
int main() {
  int value = 42;
  int *const ptr = &value;
  return read(ptr);
}
