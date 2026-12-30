/* cf-test
purpose = "Store a pointer next to an alternative integer in a class-local union type."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
class S {
  using U = union {
    const int *p;
    unsigned long long pad;
  };
  U u;

public:
  S(const int *q) : u{q} {}
  int get() const { return *u.p; }
};
int main() {
  int v = 42;
  return S(&v).get();
}
