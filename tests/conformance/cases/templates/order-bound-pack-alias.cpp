/* cf-test
purpose = "Expand the supplied identity alias before matching each pack element."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <class T> using Alias = Box<T>;
template <template <class> class C, class... Ts> int sum(C<Ts>... xs) {
  return (0 + ... + xs.x);
}
int main() { return sum<Alias>(Box<char>{13}, Box<short>{29}); }
