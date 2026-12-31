/* cf-test
purpose = "A built-in pointer type is recognized with a prefix attribute."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
struct Pick {
  template<class T> static T get(int *p) { return p; }
};
template<class T> int f(int *p) {
  if (p) {
    [[maybe_unused]] int *V = Pick::get<T *>(p);
    return *V;
  }
  return 1;
}
int main() {
  int v = 42;
  return f<int>(&v);
}
