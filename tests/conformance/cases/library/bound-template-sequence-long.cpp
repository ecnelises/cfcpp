/* cf-test
purpose = "Preserve a wider integral element type through a private alias."
clauses = ["intseq.make"]
mode = "run"
result = 42
*/
#include <utility>
template<template<class> class F> constexpr int size_of() {
  return F<long long>::size();
}
struct Owner {
private:
  template<class T> using Seq = std::make_integer_sequence<T, 42>;

public:
  static constexpr int get() { return size_of<Seq>(); }
};
static_assert(Owner::get() == 42);
int main() { return Owner::get(); }
