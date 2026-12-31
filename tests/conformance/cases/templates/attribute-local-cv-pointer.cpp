/* cf-test
purpose = "A local pointer to a const object retains its name after deduction."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
struct Pick {
  template<class T> static T get(int *p) { return p; }
};
template<class T> int f(int *p) {
  if (p) {
    [[maybe_unused]] const auto *V = Pick::get<T *>(p);
    return *V;
  }
  return 1;
}
int main() {
  int v = 42;
  return f<int>(&v);
}
