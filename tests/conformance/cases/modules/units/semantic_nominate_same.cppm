export module semantic_nominate_same;
namespace A {
template<class U> int pick(U) { return 42; }
} // namespace A
namespace B {
using A::pick;
}
namespace C {
using A::pick;
}
using namespace B;
using namespace C;
export template<class T> int run(T x) { return pick<>(x); }
