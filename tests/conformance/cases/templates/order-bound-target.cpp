/* cf-test
purpose = "Use the explicit template name to deduce elements from a target function type."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <template <class> class C, class T> int sum(C<T> v) { return v.x; }
int main() { return static_cast<int (*)(Box<int>)>(&sum<Box>)(Box<int>{42}); }
