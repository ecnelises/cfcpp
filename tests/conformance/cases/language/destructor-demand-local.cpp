/* cf-test
purpose = "Invoke the destructor of an automatic specialization."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
int main() {
  {
    X<int> x{42};
  }
  return total;
}
