/* cf-test
purpose = "Check the substituted type of a member instantiation."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
struct X {
  template<class T> static inline T v = 42;
};
template short X::v<int>; // cf-fail
int main() { return 42; }
