/* cf-test
purpose = "Construct the enclosing class in a nested class member function body."
clauses = ["class.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct Outer {
  struct Inner {
    Outer make() const { return Outer{42}; }
  };
  int value;
};
int main() { return Outer::Inner{}.make().value; }
