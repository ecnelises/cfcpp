/* cf-test
purpose = "Several class specializations can grant the same primary access before it becomes visible."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
template<class T> class A {
  template<class> friend struct F;
  int x = 42;
};
A<int> ai;
A<char> ac;
template<class T> struct F {
  int f() { return ai.x + ac.x - 42; }
};
int main() { return F<int>{}.f(); }
