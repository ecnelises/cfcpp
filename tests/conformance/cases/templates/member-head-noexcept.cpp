/* cf-test
purpose = "An exception specification refers to the enclosing constant by position."
clauses = ["temp.mem", "except.spec"]
mode = "run"
result = 42
*/
template<bool B> struct Box {
  template<class T> T get(T v) noexcept(B);
};
template<bool N> template<class U> U Box<N>::get(U v) noexcept(N) { return v; }
int main() { return noexcept(Box<true>{}.get(1)) ? 42 : 0; }
