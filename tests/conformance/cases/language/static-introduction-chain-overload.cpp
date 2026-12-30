/* cf-test
purpose = "Retain a reintroduced overload alongside the derived class declaration."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct Root {
protected:
  static int f(int n) { return n + 1; }
};
struct Mid : private Root {
protected:
  using Root::f;
};
struct Top : private Mid {
public:
  using Mid::f;
  static int f(void *);
};
int main() { return Top::f(41); }
