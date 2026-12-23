/* cf-test
purpose = "A placeholder default with equal value and different deduced type does not match."
clauses = ["temp.param", "temp.arg.nontype", "temp.expl.spec"]
mode = "run"
result = 42
*/
template <class T, auto N = 42> struct Size {
  int n = 0;
};
template <> struct Size<int> {
  int n = 42;
};
int main() {
  if (Size<int, 42u>{}.n || Size<int, 42LL>{}.n)
    return 1;
  return Size<int, 42>{}.n;
}
