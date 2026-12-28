/* cf-test
purpose = "Check the order of paired class and alias template arguments."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... T> struct List {};
template<class... U> struct A {
  template<class... V> using seq = List<Pair<U, V>...>;
};
int f(List<Pair<int, char>, Pair<short, int>>) { return 42; }
int main() { return f(A<int, short>::seq<char, int>{}); }
