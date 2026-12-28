export module semantic_adl_overloads;
inline int pick(int) { return 1; }
namespace API {
inline int pick(double) { return 1; }
inline int pick(long) { return 1; }
inline int pick(int) { return 42; }
export template<class T> int run(T x) { return pick(x); }
} // namespace API
