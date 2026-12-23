/* cf-test
purpose = "Recursive class pointers instantiate only the accessed layers."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T v;
  X<T *> *next;
};
int main() {
  X<int> a{42, nullptr};
  return a.v;
}
