export module semantic_nominate_pointer;
namespace A {
template<class T> int pick(T) { return 0; }
} // namespace A
namespace B {
template<class T> int pick(T *) { return 42; }
} // namespace B
using namespace A;
using namespace B;
export template<class T> int run(T x) { return pick(x); }
