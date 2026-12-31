/* cf-test
purpose = "Apply the supplied template inside a dependent template-id."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <class T> struct Alt {
  T x;
};
template <template <class> class C, class T> int sum(Box<C<T>> v) {
  return v.x.x;
}
int main() { return sum<Alt>(Box<Alt<int>>{{42}}); }
