/* cf-test
purpose = "Define a class template member declared with a function type."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int);
template<class T> struct S {
  F f;
};
template<class T> int S<T>::f(int n) { return n; }
int main() { return S<int>{}.f(42); }
