/* cf-test
purpose = "Find a private member after several access labels."
clauses = ["class.mem"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int p;

protected:
  int k = 0;

public:
  int f(T x) {
    int n = x;
    return missing(n);
  }

private:
  static int missing(int x) { return x; }
};
int main() { return S<int>{}.f(42); }
