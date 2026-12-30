/* cf-test
purpose = "Use this as a pointer init-capture."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct F {
  int (*f)(void);
};
struct X {
  int n = 42;
  int x = [&, self = this] { return self->n; }();
};
int main() { return X{}.x; }
