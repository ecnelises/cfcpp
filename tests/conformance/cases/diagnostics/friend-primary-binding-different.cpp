/* cf-test
purpose = "Do not treat distinct specializations as interchangeable pointers."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.overload.none"
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  F<int> *f(F<int> *p) { return p; }
};
int main() {
  F<char> a{};
  return F<int>{}.f(&a) ? 42 : 1; // cf-fail
}
