/* cf-test
purpose = "Keep the resolved class of a dependent member address when its declaration follows the template."
clauses = ["temp.dep", "expr.unary.op", "dcl.type.decltype"]
mode = "run"
result = 42
*/
template <class T> using Method = decltype(&T::operator());
template <class T> using Data = decltype(&T::n);

struct Later {
  int n;
  int operator()(int delta) const & noexcept { return n + delta; }
};

int main() {
  Later value{40};
  Method<Later> call = &Later::operator();
  Data<Later> data = &Later::n;
  return (value.*call)(42 - value.*data);
}
