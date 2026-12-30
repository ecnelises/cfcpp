/* cf-test
purpose = "Resolve the inherited anonymous member after substituting a dependent base."
clauses = ["class.union.anon", "temp.dep"]
mode = "run"
result = 42
*/
struct Base {
protected:
  union {
    int x;
    long y;
  };

public:
  Base() : x(42) {}
};
template<class T> struct D : T {
  int get() const { return this->x; }
};
int main() { return D<Base>{}.get(); }
