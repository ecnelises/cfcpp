/* cf-test
purpose = "Deduce an alias template expansion used as the function result."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> using P = T *;
int x = 42;
template <class T> P<T> get() { return &x; }
int main() {
  int *(*p)() = get;
  return *p();
}
