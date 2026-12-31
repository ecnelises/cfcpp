/* cf-test
purpose = "Match a sibling taking a template template parameter inside a namespace."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace n {
template<class> struct Box {};
struct Outer {
  template<template<class> class P> class It;
  template<class T> class Handle {
    int x = 42;
    template<template<class> class Q> friend class It;
  };
  template<template<class> class P> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
} // namespace n
int main() {
  n::Outer::It<n::Box> i;
  return i.run();
}
