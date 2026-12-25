/* cf-test
purpose = "A template template parameter uses the nested defaults on the member definition."
clauses = ["temp.local", "temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<class T> struct Size { static constexpr int n = sizeof(T); };
template<template<class X = char> class F> struct Outer { int get(); };
template<template<class Y = int> class G> int Outer<G>::get() {
  return G<>::n == sizeof(int) ? 42 : 1;
}
int main() { Outer<Size> value; return value.get(); }
