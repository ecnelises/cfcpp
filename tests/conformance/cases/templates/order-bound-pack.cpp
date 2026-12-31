/* cf-test
purpose = "Substitute one explicit template throughout a heterogeneous parameter pack."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <template <class> class C, class... Ts> int sum(C<Ts>... xs) {
  return (0 + ... + xs.x);
}
int main() { return sum<Box>(Box<char>{13}, Box<short>{29}); }
