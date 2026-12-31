/* cf-test
purpose = "Obtain the generated sequence length through a private template argument."
clauses = ["intseq.make", "temp.arg.template"]
mode = "run"
result = 42
*/
#include <utility>
template<template<class> class F> constexpr int size_of() {
  return F<int>::size();
}
struct Owner {
private:
  template<class T> using Seq = std::make_integer_sequence<T, 42>;

public:
  static constexpr int get() { return size_of<Seq>(); }
};
static_assert(Owner::get() == 42);
int main() { return Owner::get(); }
