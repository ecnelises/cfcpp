/* cf-test
purpose = "Match the pointed-to type in a function template result."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
int x = 42;
template <class T> T *ptr() { return &x; }
int main() {
  int *(*p)() = ptr;
  return *p();
}
