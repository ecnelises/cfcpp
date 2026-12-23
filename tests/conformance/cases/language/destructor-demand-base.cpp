/* cf-test
purpose = "Call an instantiated base destructor."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
struct Y : X<int> {};
int main() {
  {
    Y y{{42}};
  }
  return total;
}
