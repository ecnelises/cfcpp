/* cf-test
purpose = "Separate attribute groups precede a deduced pointer."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
struct Pick {
  template<class T> static T get(int *p) { return p; }
};
template<class T> int f(int *p) {
  if (p) {
    [[maybe_unused]] [[gnu::unused]] auto *V = Pick::get<T *>(p);
    return *V;
  }
  return 1;
}
int main() {
  int v = 42;
  return f<int>(&v);
}
