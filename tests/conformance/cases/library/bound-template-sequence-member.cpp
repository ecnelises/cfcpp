/* cf-test
purpose = "Use a length dependent on the owner of the private template."
clauses = ["intseq.make", "temp.arg.template"]
mode = "run"
result = 42
*/
#include <utility>
template<class T> struct Wrapper {
private:
  template<class U> using Seq = std::make_integer_sequence<U, T(42)>;

public:
  template<template<class> class F> static constexpr int size_of() {
    return F<int>::size();
  }
  static constexpr int f() { return size_of<Seq>(); }
};
int main() { return Wrapper<long>::f(); }
