/* cf-test
purpose = "Do not count the overloaded comma as a friend list separator."
clauses = ["class.friend", "over.oper"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class T> class X {
  T n = 42;
  friend T operator,(int, X x) { return x.n; }
};
int main() { return (1, X<int>{}); }
