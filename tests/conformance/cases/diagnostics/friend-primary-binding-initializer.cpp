/* cf-test
purpose = "A static data initializer still sees an incomplete different specialization."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.incomplete"
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  static constexpr int value = sizeof(T);
  static constexpr int k = F<int>::value; // cf-fail
};
int main() { return F<char>::k + 38; }
