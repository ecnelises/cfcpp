/* cf-test
purpose = "Generate an empty sequence in the callee."
clauses = ["intseq.make"]
mode = "run"
result = 42
*/
#include <utility>
template<template<class> class F> constexpr int size_of() {
  return F<int>::size() + 42;
}
struct Owner {
private:
  template<class T> using Seq = std::make_integer_sequence<T, 0>;

public:
  static constexpr int get() { return size_of<Seq>(); }
};
static_assert(Owner::get() == 42);
int main() { return Owner::get(); }
