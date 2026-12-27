/* cf-test
purpose = "Rank implicit base constructors against converting and forwarding constructors for a derived argument."
clauses = ["over.match.ctor", "over.ics.rank", "dcl.init", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Base {
  int value;
  Base() : value(42) {}
  Base(int n) : value(n) {}
};
struct Derived : Base {
  operator int() const { return 1; }
};
struct Forward {
  int value;
  Forward() : value(2) {}
  template<class T> Forward(T &&) : value(42) {}
};
struct Child : Forward {};
struct Explicit {
  int value;
  Explicit() : value(42) {}
  template<class T> explicit Explicit(T &&) : value(3) {}
};
struct Other : Explicit {};
int main() {
  Derived d;
  Base a(d);
  Child c;
  Forward b = c;
  Other o;
  Explicit e = o;
  return a.value == 42 && Base(d).value == 42 && b.value == 42 &&
         Explicit(o).value == 3 ? e.value : 0;
}
