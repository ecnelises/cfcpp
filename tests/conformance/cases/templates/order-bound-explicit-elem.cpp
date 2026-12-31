/* cf-test
purpose = "Extend an explicit prefix of element types under a supplied class template."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <template <class> class C, class... Ts> int sum(C<Ts>... xs) {
  return (0 + ... + xs.x);
}
int main() { return sum<Box, char>(Box<char>{13}, Box<short>{29}); }
