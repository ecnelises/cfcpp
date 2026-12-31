/* cf-test
purpose = "Leading and trailing attributes can attach to the same declaration."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
struct Pick {
  template<class T> static T get(int *p) { return p; }
};
template<class T> int f(int *p) {
  if (p) {
    [[maybe_unused]] auto *V [[maybe_unused]] = Pick::get<T *>(p);
    return *V;
  }
  return 1;
}
int main() {
  int v = 42;
  return f<int>(&v);
}
