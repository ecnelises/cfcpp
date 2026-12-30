/* cf-test
purpose = "Form a nested alias from the declared type of a dependent enumerator."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum class F { mark = 42 };
template<class T> struct H {
  using A = decltype(T::mark);
};
int main() { return (int)H<F>::A::mark; }
