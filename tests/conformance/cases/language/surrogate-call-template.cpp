/* cf-test
purpose = "A member call operator template can beat a conversion on the implicit argument."
clauses = ["over.call.object", "temp.deduct.call"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
struct Task {
  operator Fn() const { return add; }
  template<class T> int operator()(T) const { return 42; }
};
int main() { return Task{}(1); }
