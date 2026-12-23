/* cf-test
purpose = "A non-copyable lvalue needs an explicit move to be yielded by value."
clauses = ["coro.generator.promise"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <generator>
struct M {
  M() {}
  M(M &&) {}
  M(const M &) = delete;
};
std::generator<M> f(M x) { co_yield x; } // cf-fail
