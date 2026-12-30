/* cf-test
purpose = "Accept a declaration attribute that may appertain to a class template."
clauses = ["class.pre", "dcl.attr.unused"]
mode = "run"
result = 42
*/
template<class T> struct [[maybe_unused]] X {
  T i = 42;
};
int main() { return X<int>{}.i; }
