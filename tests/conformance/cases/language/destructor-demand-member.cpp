/* cf-test
purpose = "Invoke a destructor through implicit enclosing destruction."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
struct Y {
  X<int> x;
};
int main() {
  {
    Y y{{42}};
  }
  return total;
}
