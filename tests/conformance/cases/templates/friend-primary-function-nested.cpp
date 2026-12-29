/* cf-test
purpose = "Keep distinct classes nested in two specializations."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct Y {
    template<class U> friend int f(Y, U) { return sizeof(T); }
  };
};
int main() { return f(X<int>::Y{}, 0) + f(X<double>::Y{}, 0) + 30; }
