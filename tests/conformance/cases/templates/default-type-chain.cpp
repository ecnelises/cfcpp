/* cf-test
purpose = "Each default sees the preceding bindings of its own template even when the caller permutes its arguments."
clauses = ["temp.param", "temp.arg", "temp.alias"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair { A first; B second; };
template<class X, class Y = X *, class Z = Pair<Y, const X>> using Result = Z;
template<class A, class B> using Flip = Result<B>;
int main() {
  int i = 40;
  Flip<short, int> pair{&i, 2};
  Pair<int *, const int> &p = pair;
  return *p.first + p.second;
}
