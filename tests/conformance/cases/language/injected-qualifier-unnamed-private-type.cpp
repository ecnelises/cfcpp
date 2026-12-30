/* cf-test
purpose = "Use a public member on a returned object without naming its private type."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct T {
    int f() { return 42; }
  };

public:
  static T make() { return {}; }
};
int main() { return A::make().f(); }
