/* cf-test
purpose = "Explicitly destroy the active member of a union."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
union U {
  X<int> x;
  U() : x{42} {}
  ~U() { x.~X(); }
};
int main() {
  {
    U u;
  }
  return total;
}
