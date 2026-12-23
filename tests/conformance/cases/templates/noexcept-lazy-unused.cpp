/* cf-test
purpose = "Instantiating a class leaves an unused member exception specification uninstantiated."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Box {
  int n;
  int bad() noexcept(T::missing);
  int good() { return n; }
};
int main() {
  Box<int> box{42};
  return box.good();
}
