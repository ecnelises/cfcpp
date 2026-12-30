/* cf-test
purpose = "Find an enclosing private type alias inside the base template argument."
clauses = ["basic.scope.class"]
mode = "run"
result = 42
*/
template<class> struct Base {
  int n = 42;
};
class Outer {
  struct Inner;
  using I = int;

public:
  static int run();
};
struct Outer::Inner : Base<Outer::I> {};
int Outer::run() { return Inner{}.n; }
int main() { return Outer::run(); }
