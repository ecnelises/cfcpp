/* cf-test
purpose = "Keep outer and inner arguments distinct across specializations."
clauses = ["temp.mem", "temp.inst"]
mode = "run"
result = 42
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
  template<class T> struct B;
};
template<class U> template<class T> struct A<U>::B : C {
  U m;
  T n;
  int value() { return m + n; }
};
int main() {
  A<int>::B<short> a{};
  A<short>::B<int> b{};
  a.m = 2;
  b.n = 40;
  return a.value() + b.value();
}
