/* cf-test
purpose = "A by-value object instantiates the assertion in a member class."
clauses = ["temp.inst", "temp.mem.class"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct A {
  struct B { static_assert(sizeof(T) > 1); T x; }; // cf-fail
};
A<char>::B b;
int main() { return 0; }
