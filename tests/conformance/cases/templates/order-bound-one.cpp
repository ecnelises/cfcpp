/* cf-test
purpose = "Deduce an element after substituting the explicit primary template."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <template <class> class C, class T> int sum(C<T> v) { return v.x; }
int main() { return sum<Box>(Box<int>{42}); }
