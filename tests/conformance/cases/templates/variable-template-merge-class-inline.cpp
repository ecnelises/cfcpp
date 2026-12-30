/* cf-test
purpose = "A static inline member variable template is defined inside the class."
clauses = ["class.static.data", "dcl.inline"]
mode = "run"
result = 42
*/
struct X {
  template<class T> inline static T v = 42;
};
int main() { return X::v<int>; }
