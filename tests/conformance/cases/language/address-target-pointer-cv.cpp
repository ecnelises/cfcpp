/* cf-test
purpose = "Remove a pointee const qualifier while deducing the pointed-to result type."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
int x = 42;
template <class T> const T *read() { return &x; }
int main() {
  const int *(*p)() = read;
  return *p();
}
