export module semantic_using_after;
namespace D {
template<class T> int pick(T) { return 42; }
} // namespace D
namespace API {
using D::pick;
}
namespace D {
template<class T> int pick(T *) { return 0; }
} // namespace D
namespace API {
export template<class U> int run(U x) { return pick(x); }
} // namespace API
