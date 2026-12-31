/* cf-test
purpose = "Use a one-element bool sequence through the same alias."
clauses = ["intseq.make", "intseq.intseq"]
mode = "run"
result = 42
*/
#include <utility>
template<template<class> class F> constexpr int size_of() {
  return 41 + F<bool>::size();
}
struct Owner {
private:
  template<class T> using Seq = std::make_integer_sequence<T, true>;

public:
  static constexpr int get() { return size_of<Seq>(); }
};
static_assert(Owner::get() == 42);
int main() { return Owner::get(); }
